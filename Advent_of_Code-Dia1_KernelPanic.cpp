#include <iostream>
#include <string>
#include "HashTable.h"
using namespace std;

int main() {
    HashTable<int> tabla(2003);   // key = id, value = veces que aparece
    ListLinked<int> ids;          // ids distintos, para poder recorrer la tabla
    int id;

    while (cin >> id) {
        string key = to_string(id);
        try {
            // remove devuelve el value, que se vuelve a insertar sumando 1
            int veces = tabla.remove(key);
            tabla.insert(key, veces + 1);
        } catch (runtime_error &e) {
            tabla.insert(key, 1);
            ids.append(id);
        }
    }

    // Recorremos los ids guardando los 3 con mas apariciones
    int topId[3] = {0, 0, 0};
    int topVeces[3] = {0, 0, 0};

    for (int i = 0; i < ids.size(); i++) {
        int actual = ids.get(i);
        int veces = tabla[to_string(actual)];

        for (int k = 0; k < 3; k++) {
            if (veces > topVeces[k]) {
                // desplazamos los siguientes una posicion hacia abajo
                for (int j = 2; j > k; j--) {
                    topVeces[j] = topVeces[j - 1];
                    topId[j] = topId[j - 1];
                }
                topVeces[k] = veces;
                topId[k] = actual;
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
