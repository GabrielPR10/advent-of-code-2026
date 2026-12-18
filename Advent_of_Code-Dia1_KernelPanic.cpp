#include <iostream>
using namespace std;

const int M = 2003;  // tamano de la tabla (primo)

struct Celda {
    int id = 0;
    int veces = 0;   // veces == 0 significa celda libre
};

Celda tabla[M];

int funcionHash(int id) {
    return id % M;
}

// Suma 1 a las apariciones de id (sondeo lineal si hay colision)
void insertar(int id) {
    int pos = funcionHash(id);
    while (tabla[pos].veces != 0 && tabla[pos].id != id) {
        pos = (pos + 1) % M;
    }
    tabla[pos].id = id;
    tabla[pos].veces++;
}

int main() {
    int id;
    while (cin >> id) {
        insertar(id);
    }

    // Recorremos la tabla guardando los 3 IDs con mas apariciones
    int topId[3] = {0, 0, 0};
    int topVeces[3] = {0, 0, 0};

    for (int i = 0; i < M; i++) {
        if (tabla[i].veces == 0) continue;

        for (int k = 0; k < 3; k++) {
            if (tabla[i].veces > topVeces[k]) {
                // desplazamos los siguientes una posicion hacia abajo
                for (int j = 2; j > k; j--) {
                    topVeces[j] = topVeces[j - 1];
                    topId[j] = topId[j - 1];
                }
                topVeces[k] = tabla[i].veces;
                topId[k] = tabla[i].id;
                break;
            }
        }
    }

    long long producto = 1;
    for (int k = 0; k < 3; k++) {
        cout << topId[k] << " (" << topVeces[k] << " veces)" << endl;
        producto *= topId[k];
    }
    cout << "Resultado: " << producto << endl;

    return 0;
} 
