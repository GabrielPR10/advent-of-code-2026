#include <iostream>

using namespace std;

// Convierte cada carácter de color en su posición dentro del ciclo [0..5]
int color_a_indice(char c) {
    switch (c) {
        case 'r': return 0; // Red
        case 'o': return 1; // Orange
        case 'y': return 2; // Yellow
        case 'g': return 3; // Green
        case 'b': return 4; // Blue
        case 'v': return 5; // Violet
        default:  return -1;
    }
}

int main() {
    cin.sync_with_stdio(false);
    cin.tie(nullptr);

    int actual = 0; // El robot comienza siempre en un punto rojo ('r' -> 0)
    long long distancia_total = 0;
    char instruccion;

    // Lectura carácter a carácter desde stdin (ignora espacios y saltos de línea)
    while (cin >> instruccion) {
        int destino = color_a_indice(instruccion);
        if (destino == -1) {
            cerr << "Error: color no reconocido '" << instruccion << "'.\n";
            return 1;
        }

        // Distancia al siguiente waypoint del color indicado en el ciclo de 6
        int pasos = (destino - actual + 6) % 6;
        if (pasos == 0) {
            pasos = 6; // Si ya está en ese color, avanza una vuelta completa
        }

        distancia_total += pasos;
        actual = destino;
    }

    cout << "Distancia total recorrida: " << distancia_total << '\n';

    return 0;
} 
