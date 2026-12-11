========================================================================
DÍA 10: ICY EXPANSE
========================================================================


1. TÉCNICA EMPLEADA
------------------------------------------------------------------------
Grafos.


2. EXPLICACIÓN DEL PROGRAMA
------------------------------------------------------------------------
El programa recibe varios mapas separados por líneas en blanco con
robots ('@'), refugios ('S') y obstáculos ('#'), y calcula el mínimo
número de pasos para meter cada robot en un refugio distinto,
multiplicando al final los resultados de todas las regiones.
Cada región se resuelve en dos pasos usando grafos: primero lanzamos un
BFS desde cada robot para calcular su distancia mínima en pasos hasta
todos los refugios sin chocar con los cristales ('#'). Después, con esa
tabla de distancias montamos un grafo bipartito entre robots y refugios
y aplicamos el Algoritmo Húngaro (Kuhn-Munkres) para encontrar la
asignación de coste mínimo que evita que dos robots vayan al mismo sitio.


3. COMPILACIÓN Y EJECUCIÓN
------------------------------------------------------------------------
Compilador: g++

- Compilar:
  g++ -std=c++17 -O2 -Wall icy_expanse.cpp -o icy_expanse

- Ejecutar:
  ./icy_expanse < input.txt
======================================================================== 
