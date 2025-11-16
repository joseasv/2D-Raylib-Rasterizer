#include "libs/colision.h"
#include "libs/entidad.h"
#include "libs/geometria.h"
#include "libs/rasterizador.h"

#include "raylib.h"

#include <string>
#include <vector>

#if defined(PLATFORM_WEB)
#include <emscripten/emscripten.h>
#endif

// Constantes globales de la escena
const int SCREEN_WIDTH = 800;
const int SCREEN_HEIGHT = 600;

// --- Función de Ayuda para crear texturas ---
Image CargarTexturaOPlaceholder(const char* nombreArchivo, Color fallbackColor)
{
    Image textura = LoadImage(nombreArchivo);
    if (textura.data == NULL) {
        // Si falla, crea una textura de 64x64
        textura = GenImageColor(64, 64, fallbackColor);
    }
    return textura;
}

int main(void)
{
    // --- 1. Configuración de Raylib y Ventana ---
    InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "Rasterizador 2D (Juego de prueba)");
    SetTargetFPS(60);
    HideCursor();

    // --- 2. Creación de buffers ---
    Image buffer_cpu = GenImageColor(SCREEN_WIDTH, SCREEN_HEIGHT, BLACK);
    Texture2D lienzo = LoadTextureFromImage(buffer_cpu);
    std::vector<std::vector<float>> depthBuffer(
        SCREEN_HEIGHT,
        std::vector<float>(SCREEN_WIDTH, 0.0f));

    // --- 3. Cargar Recursos (Texturas) ---
    Image texJugadorImg = CargarTexturaOPlaceholder("resources/textura.png", BLUE);
    Image texOpcionImg = CargarTexturaOPlaceholder("resources/opcion.png", ORANGE);
    Image texPowerUpImg = CargarTexturaOPlaceholder("resources/potenciador.png", GREEN);

    Color* texJugadorPix = LoadImageColors(texJugadorImg);
    Color* texOpcionPix = LoadImageColors(texOpcionImg);
    Color* texPowerUpPix = LoadImageColors(texPowerUpImg);

    // --- 4. Definición de Modelos (Plantillas) ---

    const std::vector<VerticeModelo> modelo_cuadrado = {
        // Mapeo (0,0) Arriba-Izquierda
        { { -20, -20 }, { 0.0, 1.0 } }, // Abajo-Izq (V=1.0)
        { { 20, -20 }, { 1.0, 1.0 } }, // Abajo-Der (V=1.0)
        { { 20, 20 }, { 1.0, 0.0 } }, // Arriba-Der (V=0.0)
        { { -20, 20 }, { 0.0, 0.0 } } // Arriba-Izq (V=0.0)
    };

    // --- 5. Crear Entidades (¡en la Pila!) ---

    // Jugador se crea directamente en la pila.
    Jugador jugador(modelo_cuadrado, texJugadorImg, texJugadorPix, 20.0f, 3.0f);
    jugador.posicion = { SCREEN_WIDTH / 2.0f, SCREEN_HEIGHT / 2.0f };

    // Potenciador también.
    Potenciador potenciador(modelo_cuadrado, texPowerUpImg, texPowerUpPix, 20.0f, 2.0f);
    potenciador.Reposicionar(SCREEN_WIDTH, SCREEN_HEIGHT);

    // Vector de opciones
    std::vector<Opcion> opciones;

// --- 6. Bucle Principal del Juego ---
#if defined(PLATFORM_WEB)
    emscripten_set_main_loop(UpdateDrawFrame, 0, 1);
#else
    while (!WindowShouldClose()) {
        // --- 7. Lógica de Actualización (Update) ---

        // 7.1. Actualizar Jugador
        jugador.Actualizar(SCREEN_WIDTH, SCREEN_HEIGHT);

        // 7.2. Actualizar Opciones (¡Lógica de Seguimiento Gradius!)
        glm::vec2 posicion_objetivo = jugador.posicion;
        for (Opcion& opcion : opciones) {
            opcion.Actualizar(posicion_objetivo); // Pasar la posición del líder
            posicion_objetivo = opcion.posicion; // La siguiente opción seguirá a esta
        }

        // 7.3. Actualizar Potenciador (y colisiones)
        if (potenciador.activa) {
            potenciador.Actualizar(SCREEN_WIDTH, SCREEN_HEIGHT);

            // Comprobar colisión
            if (ComprobarColisionCirculos(jugador.colision, potenciador.colision)) {
                potenciador.activa = false;

                // ¡Crear nueva Opcion en la pila y copiarla al vector!
                Opcion nuevaOpcion(modelo_cuadrado, texOpcionImg, texOpcionPix, 8.0f, 2.5f);
                // Iniciar en la posición del jugador
                nuevaOpcion.posicion = jugador.posicion;
                opciones.push_back(nuevaOpcion); // Se añade una copia
            }
        } else {
            // Reposicionar solo si no está activo
            potenciador.Reposicionar(SCREEN_WIDTH, SCREEN_HEIGHT);
        }

        // --- 8. Ciclo de Dibujado (Draw) ---

        LimpiarDepthBuffer(depthBuffer);
        ImageClearBackground(&buffer_cpu, BLACK);

        // 8.1. Dibujar Jugador (Z=3.0)
        jugador.Dibujar(buffer_cpu, depthBuffer);

        // 8.2. Dibujar Potenciador (Z=2.0)
        potenciador.Dibujar(buffer_cpu, depthBuffer); // (La función base ya comprueba 'activa')

        // 8.3. Dibujar Opciones (Z=2.5)
        for (Opcion& opcion : opciones) {
            opcion.Dibujar(buffer_cpu, depthBuffer);
        }

        // 8.4. Vaciado a GPU
        UpdateTexture(lienzo, buffer_cpu.data);

        // 8.5. Dibujado de Raylib
        BeginDrawing();
        {
            ClearBackground(BLACK);
            DrawTexture(lienzo, 0, 0, WHITE);

            DrawFPS(10, 10);
            std::string hud_texto = "Opciones: " + std::to_string(opciones.size());
            DrawText(hud_texto.c_str(), 10, 40, 20, GREEN);
        }
        EndDrawing();
    }
#endif

    // --- 9. Limpieza ---
    UnloadImageColors(texJugadorPix);
    UnloadImageColors(texOpcionPix);
    UnloadImageColors(texPowerUpPix);
    UnloadImage(texJugadorImg);
    UnloadImage(texOpcionImg);
    UnloadImage(texPowerUpImg);
    UnloadImage(buffer_cpu);
    UnloadTexture(lienzo);
    CloseWindow();

    return 0;
}
