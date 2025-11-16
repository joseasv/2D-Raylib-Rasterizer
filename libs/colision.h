#pragma once

#include "geometria.h" // Para la struct CirculoColision

/**
 * @brief Comprueba la colisión entre dos círculos usando el método
 * de distancias al cuadrado (optimizado, sin usar sqrt).
 *
 * @param c1 Primer círculo.
 * @param c2 Segundo círculo.
 * @return true si hay colisión, false si no.
 */
static inline bool ComprobarColisionCirculos(const CirculoColision& c1, const CirculoColision& c2)
{
    // 1. Calcular la diferencia en los ejes X e Y
    float dx = c2.centro.x - c1.centro.x;
    float dy = c2.centro.y - c1.centro.y;

    // 2. Calcular la distancia al cuadrado (Evita usar sqrt)
    float distanciaCuadrada = (dx * dx) + (dy * dy);

    // 3. Calcular la suma de los radios
    float sumaRadios = c1.radio + c2.radio;

    // 4. Calcular la suma de radios al cuadrado
    float sumaRadiosCuadrada = sumaRadios * sumaRadios;

    // 5. Comparar los cuadrados
    return distanciaCuadrada < sumaRadiosCuadrada;
}
