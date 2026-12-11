========================================================================
DÍA 1: DUSTY SHED
========================================================================


1. TÉCNICA EMPLEADA
------------------------------------------------------------------------
Tablas Hash.


2. EXPLICACIÓN DEL PROGRAMA
------------------------------------------------------------------------
El programa lee una lista larga de identificadores de contenedores desde
la entrada estándar y calcula cuáles son los tres que más veces se
repiten para multiplicar sus IDs.
Para no tener que recorrer la lista entera cada vez que comprobamos un
número, usamos una tabla hash (unordered_map) donde la clave es el ID
del contenedor y el valor es el número de veces que ha salido. Así
contamos todo de una sola pasada en tiempo medio O(1) por elemento. Al
final pasamos los resultados a un vector y ordenamos solo los 3 primeros
con partial_sort para sacar el producto final.


3. COMPILACIÓN Y EJECUCIÓN
------------------------------------------------------------------------
Compilador: g++

- Compilar:
  g++ -std=c++17 -O2 -Wall dusty_shed.cpp -o dusty_shed

- Ejecutar:
  ./dusty_shed < input.txt
======================================================================== 
