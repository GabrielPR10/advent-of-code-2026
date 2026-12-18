========================================================================
DÍA 10: ICY EXPANSE
========================================================================


1. TÉCNICA EMPLEADA
------------------------------------------------------------------------
Grafos.


2. EXPLICACIÓN DEL PROGRAMA
------------------------------------------------------------------------
El programa lee varios mapas separados por líneas en blanco con robots ('@'), refugios ('S') y obstáculos ('#'), y calcula el mínimo número de pasos para llevar cada robot a un refugio distinto, multiplicando al final el resultado de todas las regiones.

Cada región se resuelve en dos pasos: primero lanzamos un recorrido en anchura (BFS) con una cola manual (colaF y colaC) desde cada robot para sacar su distancia mínima en pasos hasta todos los refugios evitando los obstáculos ('#') y guardarlas en la matriz coste. Después, aplicamos backtracking (función asignar) para probar las asignaciones de refugios distintos a cada robot y usamos una cota inferior (cota) para podar las ramas que ya no pueden mejorar la mejor solución encontrada.


3. COMPILACIÓN Y EJECUCIÓN
------------------------------------------------------------------------
Compilador: g++

- Compilar:
  g++ -std=c++17 -O2 -Wall Advent_of_Code-Dia10_KernelPanic.cpp -o Advent_of_Code-Dia10_KernelPanic

- Ejecutar:
  ./Advent_of_Code-Dia10_KernelPanic < input.txt
======================================================================== 
