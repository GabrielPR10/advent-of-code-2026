========================================================================
DÍA 9: PEACEFUL PARLOR
========================================================================


1. TÉCNICA EMPLEADA
------------------------------------------------------------------------
Grafos.


2. EXPLICACIÓN DEL PROGRAMA
-----------------------------------------------------------------------
El programa intenta reconstruir una placa de circuito impreso representada
como una cuadrícula con obstáculos ('#'), pistas sanas ('|', '-', 'F',
'7', 'L', 'J') y pistas dañadas ('.'), sabiendo que toda pista conecta
exactamente hacia dos direcciones ortogonales.
Tratamos la cuadrícula como un grafo donde cada celda se relaciona con
sus 4 vecinos (arriba, abajo, izquierda y derecha). Metemos todas las
celdas dañadas en una cola (BFS) y vamos deduciendo qué pieza tiene que
ir en cada una mirando qué vecinos le obligan a conectar y qué vecinos le
bloquean el paso (usando máscaras de 4 bits). Cada vez que arreglamos
una casilla, metemos sus vecinas dañadas en la cola para seguir
propagando hasta que no se pueda deducir nada más, y calculamos el tiempo
total de impresión.


3. COMPILACIÓN Y EJECUCIÓN
------------------------------------------------------------------------
Compilador: g++

- Compilar:
  g++ -std=c++17 -O2 -Wall peaceful_parlor.cpp -o peaceful_parlor

- Ejecutar:
  ./peaceful_parlor < input.txt
======================================================================== 
