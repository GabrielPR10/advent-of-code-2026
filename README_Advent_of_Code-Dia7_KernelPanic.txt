========================================================================
DÍA 7: LAVA FLOWS
========================================================================


1. TÉCNICA EMPLEADA
------------------------------------------------------------------------
Árboles + Tablas Hash.


2. EXPLICACIÓN DEL PROGRAMA
------------------------------------------------------------------------
El programa calcula las coordenadas (X, Y) del punto llamado SHOVEL a partir de un fichero de instrucciones (input.txt) donde cada regla puede ser una coordenada fija ("is at"), un desplazamiento respecto a otro punto ("from") o el punto medio entre dos puntos ("between").

Toda la lógica está en la clase ArbolReglas. Para guardar y buscar rápidamente las reglas por nombre utilizamos una tabla hash de la biblioteca estándar de C++ (unordered_map<string, vector<Regla>>). Así podemos conservar varias reglas para un mismo nombre y mantener su orden de lectura.

Después construimos recursivamente un árbol binario desde la raíz SHOVEL hacia abajo, con nodos propios: las reglas "is at" son hojas ('H'), las "from" son nodos con un hijo ('D') y las "between" son nodos con dos hijos ('M'). Si una regla no se puede resolver se prueba la siguiente del mismo nombre. Para evitar ciclos guardamos en un vector los nombres que forman el camino que se está resolviendo.

Por último, usamos un recorrido en postorden (evaluar) para calcular primero los hijos y luego el nodo. La memoria de los nodos se libera automáticamente mediante unique_ptr cuando se destruye el árbol.


3. COMPILACIÓN Y EJECUCIÓN
------------------------------------------------------------------------
Compilador: g++

No necesita ficheros externos: utiliza únicamente la biblioteca estándar de C++.

- Compilar:
  g++ -std=c++17 -O2 -Wall Advent_of_Code-Dia7_KernelPanic.cpp -o Advent_of_Code-Dia7_KernelPanic

- Ejecutar (lee input.txt de la carpeta actual):
  ./Advent_of_Code-Dia7_KernelPanic
========================================================================


4. MOTIVACIÓN DE LA ELECCIÓN
------------------------------------------------------------------------
Nos decantamos por este problema para trabajar árboles porque, aunque ningún reto los exigía directamente, al tener como máximo dos dependencias por regla encaja de forma muy natural en un árbol binario de expresión evaluado en postorden.
======================================================================== 
