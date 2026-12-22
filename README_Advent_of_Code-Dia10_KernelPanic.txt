========================================================================
DÍA 10: ICY EXPANSE
========================================================================


1. TÉCNICA EMPLEADA
------------------------------------------------------------------------
Grafos.


2. EXPLICACIÓN DEL PROGRAMA
------------------------------------------------------------------------
El programa lee varios mapas separados por líneas en blanco con robots ('@'), refugios ('S') y obstáculos ('#'), y calcula el mínimo número de pasos para llevar cada robot a su refugio, multiplicando al final el resultado de todas las regiones.

Cada región se representa con la clase Laberinto. Para cada robot lanzamos un recorrido en anchura (BFS) con una cola manual (colaF y colaC) que calcula su distancia mínima en pasos a todas las celdas evitando los obstáculos ('#'). Después buscamos el refugio alcanzable y sumamos esa distancia al total de la región.

No hace falta backtracking: el laberinto está dividido en bloques por los obstáculos, de modo que cada robot solo puede alcanzar un refugio y la asociación robot/refugio es única. Por eso el resultado de la región es simplemente la suma de las distancias de cada robot a su refugio. El programa comprueba que las regiones no superen los límites definidos (100 filas y 199 columnas) y que todas sus filas tengan la misma longitud.


3. COMPILACIÓN Y EJECUCIÓN
------------------------------------------------------------------------
Compilador: g++

- Compilar:
  g++ -std=c++17 -O2 -Wall Advent_of_Code-Dia10_KernelPanic.cpp -o Advent_of_Code-Dia10_KernelPanic

- Ejecutar:
  ./Advent_of_Code-Dia10_KernelPanic < input.txt
========================================================================


4. MOTIVACIÓN DE LA ELECCIÓN
------------------------------------------------------------------------
Elegimos este reto para grafos frente a otras opciones (como los días 3, 6 o 9) porque nos pareció el más visual e interesante para aplicar un BFS de caminos mínimos en laberintos, y además su estructura dividida en bloques nos permitió resolverlo de forma limpia y eficiente con una cola manual sin necesitar backtracking ni tablas hash adicionales.
======================================================================== 
