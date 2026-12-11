========================================================================
DÍA 2: FULMINATING FARMLAND
========================================================================


1. TÉCNICA EMPLEADA
------------------------------------------------------------------------
Ninguna de las 5 principales (se resuelve con aritmética modular y
recorrido lineal).


2. EXPLICACIÓN DEL PROGRAMA
------------------------------------------------------------------------
El programa simula el cambio de color de unos cristales que siguen siempre
el mismo orden circular de 6 colores: rojo, naranja, amarillo, verde,
azul y violeta (r, o, y, g, b, v).
Como el ciclo siempre tiene tamaño 6, no hace falta usar grafos ni
estructuras complejas. Le asignamos un número del 0 al 5 a cada color y,
conforme vamos leyendo la cadena de entrada, calculamos cuántos pulsos
hacen falta para pasar del color actual al siguiente usando módulo 6
((destino - actual + 6) % 6). Si el color pedido es el mismo en el que
ya estamos, sumamos una vuelta completa (6 pulsos).


3. COMPILACIÓN Y EJECUCIÓN
------------------------------------------------------------------------
Compilador: g++

- Compilar:
  g++ -std=c++17 -O2 -Wall fulminating_farmland.cpp -o fulminating_farmland

- Ejecutar:
  ./fulminating_farmland < input.txt
======================================================================== 
