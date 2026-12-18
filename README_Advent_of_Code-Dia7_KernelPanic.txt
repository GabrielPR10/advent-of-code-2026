========================================================================
DÍA 7: LAVA FLOWS
========================================================================


1. TÉCNICA EMPLEADA
------------------------------------------------------------------------
Árboles + Tablas Hash.


2. EXPLICACIÓN DEL PROGRAMA
------------------------------------------------------------------------
El programa calcula las coordenadas (X, Y) del punto llamado SHOVEL a partir de un fichero de instrucciones (input.txt) donde cada regla puede ser una coordenada fija ("is at"), un desplazamiento respecto a otro punto ("from") o el punto medio entre dos puntos ("between").

Para guardar y buscar rápido todas las reglas por nombre, usamos una tabla hash propia de tamaño primo (M = 4001) con encadenamiento (campo sig). Después construimos recursivamente un árbol binario desde la raíz SHOVEL hacia abajo (evitando ciclos con el vector camino): las reglas "is at" son hojas ('H'), las "from" son nodos con un hijo ('D') y las "between" son nodos con dos hijos ('M'). Por último, usamos un recorrido en postorden (evaluar) para calcular primero los hijos y luego el nodo, y otro en postorden (borrar) para liberar la memoria dinámica.


3. COMPILACIÓN Y EJECUCIÓN
------------------------------------------------------------------------
Compilador: g++

- Compilar:
  g++ -std=c++17 -O2 -Wall Advent_of_Code-Dia7_KernelPanic.cpp -o Advent_of_Code-Dia7_KernelPanic

- Ejecutar:
  ./Advent_of_Code-Dia7_KernelPanic
======================================================================== 
