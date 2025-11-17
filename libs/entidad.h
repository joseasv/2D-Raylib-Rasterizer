
#pragma once

#include "colision.h"
#include "geometria.h"
#include "rasterizador.h"

#include <cmath>
#include <vector>

// --- Definición y Cabeceras de GLM ---
#define GLM_ENABLE_EXPERIMENTAL
#include <glm/glm.hpp>
#include <glm/gtx/compatibility.hpp> // Para glm::lerp
#include <glm/gtx/matrix_transform_2d.hpp>

/**
 * @brief Clase BASE. Contiene toda la lógica y datos comunes
 * de renderizado y transformación.
 */
class EntidadBase {
public:
    // --- Estado Público (fácil de acceder) ---
    glm::vec2 posicion;
    glm::vec2 escala;
    CirculoColision colision;

    bool activa;

protected:
    // --- Datos de Renderizado (protegidos) ---
    std::vector<VerticeModelo> m_modeloVertices;
    std::vector<VerticePantalla> m_verticesPantalla;
    std::vector<Point> verticesCirculo;
    std::vector<Point> verticesCirculoPantalla;
    float m_z;
    Image m_textura;
    Color* m_pixelesTextura;

public:
    /**
     * @brief Constructor de la Entidad Base
     */
    inline EntidadBase(const std::vector<VerticeModelo>& modelo, Image textura, Color* pixeles, float radioColision, float z)
        : m_modeloVertices(modelo)
        , m_textura(textura)
        , m_pixelesTextura(pixeles)
        , m_z(z)
    {
        posicion = { 400.0f, 300.0f };
        escala = { 1.0f, 1.0f };
        activa = true;
        colision.radio = radioColision;
        verticesCirculo = GenerarVerticesCirculo(0, 0, radioColision, 8);
        verticesCirculoPantalla.resize(verticesCirculo.size());
        m_verticesPantalla.resize(m_modeloVertices.size());
    }

    // El destructor virtual es bueno, aunque no usemos punteros
    virtual ~EntidadBase() { }

    /**
     * @brief DIBUJAR. Esta función es IDÉNTICA para todas las entidades,
     * así que la definimos en la base y las clases hijas la heredan.
     */
    inline void Dibujar(Image& buffer_cpu, std::vector<std::vector<float>>& depthBuffer)
    {
        if (!activa)
            return; // No dibujar si no está activo

        // Llama al rasterizador con los vértices que 'Actualizar' calculó
        // ¡SIN CONTORNO!
        RellenarScanlineTexturizado(
            buffer_cpu,
            m_verticesPantalla,
            m_z,
            m_textura,
            m_pixelesTextura,
            depthBuffer);

        DibujarPoligonoContorno(buffer_cpu, verticesCirculoPantalla, m_z + 0.5f, depthBuffer);
    }

protected:
    /**
     * @brief Helper protegido. Calcula la matriz y transforma los vértices.
     * Las clases hijas llaman a esto al final de su 'Actualizar'.
     */
    inline void TransformarVertices()
    {
        colision.centro = posicion;

        glm::mat3 M_identidad = glm::mat3(1.0f);
        glm::mat3 M_traslacion = glm::translate(M_identidad, posicion);
        glm::mat3 M_escala = glm::scale(M_identidad, escala);
        glm::mat3 M_modelo = M_traslacion * M_escala;

        for (size_t i = 0; i < m_modeloVertices.size(); ++i) {
            const auto& v_modelo = m_modeloVertices[i];
            glm::vec3 v_homogeneo = glm::vec3(v_modelo.pos.x, v_modelo.pos.y, 1.0f);
            glm::vec3 v_transformado = M_modelo * v_homogeneo;
            m_verticesPantalla[i] = {
                { (int)std::round(v_transformado.x), (int)std::round(v_transformado.y) },
                { v_modelo.uv.x, v_modelo.uv.y }
            };
        }

        for (size_t i = 0; i < verticesCirculo.size(); ++i) {
            const auto& v_modelo = verticesCirculo[i];
            glm::vec3 v_homogeneo = glm::vec3(v_modelo.x, v_modelo.y, 1.0f);
            glm::vec3 v_transformado = M_modelo * v_homogeneo;
            verticesCirculoPantalla[i] = { (int)std::round(v_transformado.x), (int)std::round(v_transformado.y) };
        };
    }
}

;

/**
 * @brief Clase para el JUGADOR
 */
class Jugador : public EntidadBase {
private:
    glm::vec2 m_posMouseAnterior;
    float m_velocidad;

public:
    // Constructor: Llama al constructor de la EntidadBase
    inline Jugador(const std::vector<VerticeModelo>& modelo, Image textura, Color* pixeles, float radioColision, float z)
        : EntidadBase(modelo, textura, pixeles, radioColision, z)
        , m_velocidad(3.0f)
        , m_posMouseAnterior(0.0f)
    {
        // Inicializar vértices una vez
        TransformarVertices();
    }

    inline void Actualizar(int screenWidth, int screenHeight)
    {
        // --- Lógica de Movimiento (Específica del Jugador) ---
        glm::vec2 posMouseActual = { GetMousePosition().x, GetMousePosition().y };
        if (posMouseActual.x != m_posMouseAnterior.x || posMouseActual.y != m_posMouseAnterior.y) {
            posicion = posMouseActual;
            m_posMouseAnterior = posMouseActual;
        } else {
            if (IsKeyDown(KEY_RIGHT)) {
                posicion.x += m_velocidad;
            }
            if (IsKeyDown(KEY_LEFT)) {
                posicion.x -= m_velocidad;
            }
            if (IsKeyDown(KEY_UP)) {
                posicion.y -= m_velocidad;
            }
            if (IsKeyDown(KEY_DOWN)) {
                posicion.y += m_velocidad;
            }
        }

        posicion.x = std::clamp(posicion.x, 0.0f, (float)screenWidth);
        posicion.y = std::clamp(posicion.y, 0.0f, (float)screenHeight);

        // --- Lógica Común ---
        // Llamar al helper de la clase base para actualizar los vértices
        TransformarVertices();
    }
};

/**
 * @brief Clase para el POTENCIADOR
 */
class Potenciador : public EntidadBase {
public:
    inline Potenciador(const std::vector<VerticeModelo>& modelo, Image textura, Color* pixeles, float radioColision, float z)
        : EntidadBase(modelo, textura, pixeles, radioColision, z)
    {
        TransformarVertices();
    }

    inline void Reposicionar(int w, int h)
    {
        posicion.x = GetRandomValue(50, w - 50);
        posicion.y = GetRandomValue(50, h - 50);
        activa = true;
    }

    inline void Actualizar(int screenWidth, int screenHeight)
    {
        // El potenciador es estático, solo necesita actualizar sus vértices
        TransformarVertices();
    }
};

/**
 * @brief Clase para la OPCION
 */
class Opcion : public EntidadBase {
public:
    inline Opcion(const std::vector<VerticeModelo>& modelo, Image textura, Color* pixeles, float radioColision, float z)
        : EntidadBase(modelo, textura, pixeles, radioColision, z)
    {
        TransformarVertices();
    }

    inline void Actualizar(glm::vec2 posicion_objetivo)
    {
        // --- Lógica de Seguimiento Gradius ---
        glm::vec2 dirHaciaObjetivo = posicion_objetivo - posicion;

        float distancia = glm::length(dirHaciaObjetivo);
        float distanciaDeseada = 50.0f; // Distancia a mantener
        float velocidadSeguimiento = 0.1f; // Suavidad del movimiento

        if (distancia > distanciaDeseada) {
            // Interpolar suavemente hacia el objetivo
            posicion = glm::lerp(posicion, posicion_objetivo, velocidadSeguimiento);
        }

        // --- Lógica Común ---
        TransformarVertices();
    }
};
