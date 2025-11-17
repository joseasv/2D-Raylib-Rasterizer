# 2D-Raylib-Rasterizer

Rasterizador 2D por CPU creado con Raylib. Todo el trabajo relevante se encuentra en libs/rasterizador.h. Los polígonos se describen en un espacio 2D. Cada polígono es dibujado a una profundidad específica: Todos los vértices automáticamente se dibujan a un Z dado. El rasterizador se encuentra en el archivo `libs/rasterizador.h`

GLM se usa para el procesamiento de matrices de transformación 3x3 mediante `#define GLM_ENABLE_EXPERIMENTAL` (GLM se usa normalmente con matrices 4x4).

Para este rasterizador 2D, el papel de Raylib es el siguiente:
- Crear la ventana
- Crear una única textura que ocupa toda la ventana para actualizarla y dibujarla con una sola llamada a `DrawTexture`
- Cargar las imágenes usadas para las texturas de los objetos de juego y pasarlas a un arreglo de `Color` (No se usa `DrawTexture` en este caso)
- Controlar el bucle de juego o dibujado

El rasterizador 2D básicamente maneja dos buffers: un buffer de color, buffer_cpu de tipo `Image`, y un buffer de profundidad, depthBuffer de tipo `std::vector<std::vector<float>>`. Hay dos funciones principales: RellenarScanlineTexturizado y DibujarPoligonoContorno.

### RellenarScanlineTexturizado

Mediante el método de relleno de polígonos por scanline rellena un polígono con una textura.

### DibujarPoligonoContorno

Dibuja el contorno de un polígono mediante el algoritmo de Bresenham.

## Dependencias

- Raylib
- GLM

## Probar el rasterizador

Por los momentos el rasterizador se puede probar primero clonando el repositorio quickstart de Raylib, https://github.com/raylib-extras/raylib-quickstart, instalándolo y ejecutándolo al menos una vez. Luego, se copian los archivos de este repositorio a la carpeta src creada por el repositorio quickstart.

### Arquitectura del juego de prueba

El juego tiene una arquitectura muy simple: Hay 3 objetos de juego que heredan de una clase llamada EntidadBase. Esta clase define sólo un método concreto, `dibujar`. Los otros 3 objetos de juego definen un método adicional `actualizar`. Todos los objetos se definen en la pila y no en el montículo. El bucle principal primero se encarga de actualizar todos los objetos y manejar las mecánicas y, de último, se dibujan todos los objetos. El código de juego tampoco está creado de forma optimizada a propósito. Es sólo ilustrativo.
