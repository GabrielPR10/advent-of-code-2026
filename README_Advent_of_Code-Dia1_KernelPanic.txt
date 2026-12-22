========================================================================
DÍA 1: DUSTY SHED
========================================================================


1. TÉCNICA EMPLEADA
------------------------------------------------------------------------
Tablas Hash.


2. EXPLICACIÓN DEL PROGRAMA
------------------------------------------------------------------------
El programa lee una lista de identificadores numéricos desde la entrada estándar (cin) y calcula cuáles son los tres IDs que más veces se repiten para mostrarlos junto con su producto.

Para contar las apariciones utilizamos una tabla hash de la biblioteca estándar de C++ (unordered_map<int, int>), donde la clave es el ID y el valor es el número de veces que aparece. Para conservar el orden de primera aparición, guardamos cada ID distinto en un vector (vector<int>) cuando aparece por primera vez.

Al final recorremos la lista de IDs distintos una sola vez, consultando sus apariciones en la tabla, guardando los 3 IDs con más apariciones y calculamos el producto total.


3. COMPILACIÓN Y EJECUCIÓN
------------------------------------------------------------------------
Compilador: g++

No necesita ficheros externos: utiliza únicamente la biblioteca estándar de C++.

- Compilar:
  g++ -std=c++17 -O2 -Wall Advent_of_Code-Dia1_KernelPanic.cpp -o Advent_of_Code-Dia1_KernelPanic

- Ejecutar:
  ./Advent_of_Code-Dia1_KernelPanic < input.txt
========================================================================


4. MOTIVACIÓN DE LA ELECCIÓN
------------------------------------------------------------------------
Elegimos este problema sobre los demás porque es el caso más limpio y directo para aplicar únicamente una tabla hash, sin mezclarlo con grafos ni recorridos como ocurría en otros días (como el 3 o el 6), lo que nos permitió centrarnos en reutilizar nuestra tabla hash.
======================================================================== 
