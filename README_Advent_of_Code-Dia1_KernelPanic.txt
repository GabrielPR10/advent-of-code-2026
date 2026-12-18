========================================================================
DÍA 1: DUSTY SHED
========================================================================


1. TÉCNICA EMPLEADA
------------------------------------------------------------------------
Tablas Hash.


2. EXPLICACIÓN DEL PROGRAMA
------------------------------------------------------------------------
El programa lee una lista de identificadores numéricos desde la entrada estándar (cin) y calcula cuáles son los tres IDs que más veces se repiten para mostrarlos junto con su producto.

Para contar las apariciones sin recorrer toda la lista cada vez, implementamos una tabla hash propia de tamaño primo (M = 2003) usando la función hash id % M. Si dos IDs caen en la misma posición, la colisión se resuelve con sondeo lineal (avanzando de uno en uno hasta encontrar una celda libre con veces == 0 o el mismo ID). Al final recorremos la tabla una sola vez guardando los 3 IDs con más apariciones y calculamos el producto total.


3. COMPILACIÓN Y EJECUCIÓN
------------------------------------------------------------------------
Compilador: g++

- Compilar:
  g++ -std=c++17 -O2 -Wall Advent_of_Code-Dia1_KernelPanic.cpp -o Advent_of_Code-Dia1_KernelPanic

- Ejecutar:
  ./Advent_of_Code-Dia1_KernelPanic < input.txt
======================================================================== 
