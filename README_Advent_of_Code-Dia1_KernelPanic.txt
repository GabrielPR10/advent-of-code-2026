========================================================================
DÍA 1: DUSTY SHED
========================================================================


1. TÉCNICA EMPLEADA
------------------------------------------------------------------------
Tablas Hash.


2. EXPLICACIÓN DEL PROGRAMA
------------------------------------------------------------------------
El programa lee una lista de identificadores numéricos desde la entrada estándar (cin) y calcula cuáles son los tres IDs que más veces se repiten para mostrarlos junto con su producto.

Para contar las apariciones sin recorrer toda la lista cada vez, utilizamos la clase HashTable<V> de la práctica 3 (tabla hash con encadenamiento, de tamaño 2003) con V = int: la key es el ID convertido a texto y el value es el número de veces que aparece. Como la tabla no se puede recorrer, guardamos cada ID distinto la primera vez que aparece en una lista enlazada (ListLinked<int>, de la práctica 1). Al leer un ID, si su key ya existe se hace remove (que devuelve el value) y se vuelve a insert con el value + 1; si no existe (el remove lanza std::runtime_error) se hace insert con value 1 y se añade el ID a la lista.

Al final recorremos la lista de IDs distintos una sola vez, consultando sus apariciones en la tabla, guardando los 3 IDs con más apariciones y calculamos el producto total.


3. COMPILACIÓN Y EJECUCIÓN
------------------------------------------------------------------------
Compilador: g++

Necesita en la misma carpeta los ficheros de la práctica 3: HashTable.h, Dict.h, TableEntry.h, ListLinked.h, List.h y Node.h.

- Compilar:
  g++ -std=c++17 -O2 -Wall Advent_of_Code-Dia1_KernelPanic.cpp -o Advent_of_Code-Dia1_KernelPanic

- Ejecutar:
  ./Advent_of_Code-Dia1_KernelPanic < input.txt
========================================================================


4. MOTIVACIÓN DE LA ELECCIÓN
------------------------------------------------------------------------
Elegimos este problema sobre los demás porque es el caso más limpio y directo para aplicar únicamente una tabla hash, sin mezclarlo con grafos ni recorridos como ocurría en otros días (como el 3 o el 6), lo que nos permitió centrarnos en reutilizar nuestra tabla hash.
======================================================================== 
