# 2D-Raylib-Rasterizer

Rasterizador 2D por CPU creado con Raylib. Todo el trabajo relevante se encuentra en libs/rasterizador.h. Los polígonos se describen en un espacio 2D. Cada polígono es dibujado a una profundidad específica: Todos los vértices automáticamente se dibujan a un Z dado. El rasterizador 2D básicamente maneja dos buffers: un buffer de color, buffer_cpu, y un buffer de profundidad, depthBuffer. Hay dos funciones principales: RellenarScanlineTexturizado y DibujarPoligonoContorno. 

### RellenarScanlineTexturizado

Mediante el método de relleno de polígonos por scanline rellena un polígono con una textura.

### DibujarPoligonoContorno

Dibuja el contorno de un polígono mediante el algoritmo de Bresenham.

## Probar el rasterizador

Por los momentos el rasterizador se puede probar primero clonando el repositorio quickstart de Raylib, https://github.com/raylib-extras/raylib-quickstart, instalándolo y, de último copiar los archivos de este repositorio a la carpeta src creada por el repositorio quickstart.

Adicionalmente, en este enlace hay un pequeño juego de prueba creado con el rasterizador.

### Arquitectura del juego de prueba

El juego tiene una arquitectura muy simple: Hay 3 objetos de juego que heredan de una clase llamada EntidadBase. Esta clase define sólo un método concreto, `dibujar`. Los otros 3 objetos de juego definen un método adicional `actualizar`. Todos los objetos se definen en la pila y no en el montículo. El bucle principal primero se encarga de actualizar todos los objetos y manejar las mecánicas y, de último, se dibujan todos los objetos.
