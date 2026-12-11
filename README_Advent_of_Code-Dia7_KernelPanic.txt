========================================================================
DÍA 7: LAVA FLOWS
========================================================================


1. TÉCNICA EMPLEADA
------------------------------------------------------------------------
Grafos + Tablas Hash.


2. EXPLICACIÓN DEL PROGRAMA
------------------------------------------------------------------------
El programa busca las coordenadas exactas (X, Y) del punto llamado SHOVEL
a partir de un listado de instrucciones donde algunas ubicaciones tienen
coordenadas fijas, otras son desplazamientos respecto a otro punto y
otras son el punto medio entre dos ubicaciones.
Esto forma un grafo dirigido de dependencias. Para resolverlo, usamos
tablas hash (unordered_map) donde guardamos los puntos cuyas coordenadas
ya sabemos y qué reglas están esperando a que se resuelva cada punto.
Vamos metiendo en una cola (estilo BFS / orden topológico) los puntos
que ya conocemos y, al sacarlos, desbloqueamos y calculamos en cadena los
puntos que dependían de ellos hasta dar con SHOVEL.


3. COMPILACIÓN Y EJECUCIÓN
------------------------------------------------------------------------
Compilador: g++

- Compilar:
  g++ -std=c++17 -O2 -Wall lava_flows.cpp -o lava_flows

- Ejecutar:
  ./lava_flows < input.txt
======================================================================== 
