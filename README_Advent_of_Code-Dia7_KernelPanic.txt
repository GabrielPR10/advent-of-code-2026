========================================================================
DÍA 7: LAVA FLOWS
========================================================================


1. TÉCNICA EMPLEADA
------------------------------------------------------------------------
Árboles + Tablas Hash.


2. EXPLICACIÓN DEL PROGRAMA
------------------------------------------------------------------------
El programa calcula las coordenadas (X, Y) del punto llamado SHOVEL a partir de un fichero de instrucciones (input.txt) donde cada regla puede ser una coordenada fija ("is at"), un desplazamiento respecto a otro punto ("from") o el punto medio entre dos puntos ("between").

Toda la lógica está en la clase ArbolReglas, que reutiliza clases de las prácticas. Para guardar y buscar rápido las reglas por nombre usamos HashTable<Regla> (práctica 3, tabla hash con encadenamiento de tamaño M = 4001). Como un mismo nombre puede tener varias reglas y el diccionario no admite keys repetidas, cada regla se guarda con la key "nombre#k", donde k = 0, 1, 2... sigue el orden de lectura del fichero.

Después construimos recursivamente un árbol binario desde la raíz SHOVEL hacia abajo, con nodos BSNode<Dato> (práctica 3): las reglas "is at" son hojas ('H'), las "from" son nodos con un hijo ('D') y las "between" son nodos con dos hijos ('M'). Si una regla no se puede resolver se prueba la siguiente del mismo nombre. Para evitar ciclos se guarda en una lista enlazada (ListLinked<string>, práctica 1) el camino de nombres que se están resolviendo.

Por último, usamos un recorrido en postorden (evaluar) para calcular primero los hijos y luego el nodo, y otro en postorden (delete_cascade, llamado desde el destructor) para liberar la memoria dinámica.


3. COMPILACIÓN Y EJECUCIÓN
------------------------------------------------------------------------
Compilador: g++

Necesita en la misma carpeta los ficheros de la práctica 3: HashTable.h, Dict.h, TableEntry.h, BSNode.h, ListLinked.h, List.h y Node.h.

- Compilar:
  g++ -std=c++17 -O2 -Wall Advent_of_Code-Dia7_KernelPanic.cpp -o Advent_of_Code-Dia7_KernelPanic

- Ejecutar (lee input.txt de la carpeta actual):
  ./Advent_of_Code-Dia7_KernelPanic
========================================================================


4. MOTIVACIÓN DE LA ELECCIÓN
------------------------------------------------------------------------
Nos decantamos por este problema para trabajar árboles porque, aunque ningún reto los exigía directamente, al tener como máximo dos dependencias por regla encaja de forma muy natural en un árbol binario de expresión evaluado en postorden.
======================================================================== 
