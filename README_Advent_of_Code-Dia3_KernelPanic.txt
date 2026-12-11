========================================================================
DÍA 3: RHYTHMIC FACTORY
========================================================================


1. TÉCNICA EMPLEADA
------------------------------------------------------------------------
Grafos + Tablas Hash.


2. EXPLICACIÓN DEL PROGRAMA
------------------------------------------------------------------------
El programa calcula todos los números distintos que podemos conseguir en
la pantalla de un microondas empezando desde 0 y pulsando como máximo 3
botones de los disponibles (concatenar dígitos, multiplicar, dividir,
reemplazar cifras, pasar a octal o borrar).
Lo planteamos como un recorrido en anchura (BFS) por niveles sobre un
grafo implícito donde cada número es un nodo y cada botón es una arista
hacia el nuevo número que genera. Usamos un vector para ir guardando los
estados de cada nivel hasta profundidad 3 y una tabla hash (unordered_set)
para guardar los números que ya han salido y no volver a procesarlos si
los alcanzamos por otro camino. Al final sumamos todos los valores únicos.


3. COMPILACIÓN Y EJECUCIÓN
------------------------------------------------------------------------
Compilador: g++

- Compilar:
  g++ -std=c++17 -O2 -Wall rhythmic_factory.cpp -o rhythmic_factory

- Ejecutar:
  ./rhythmic_factory < input.txt
======================================================================== 
