#include <iostream>
#include <string>
#include <unordered_map>
#include <vector>
using namespace std;

int main() {
    unordered_map<int, int> tabla; // key = ID, value = veces que aparece
    vector<int> ids;               // IDs distintos, en orden de primera aparicion
    int id;

    while (cin >> id) {
        auto it = tabla.find(id);
        if (it != tabla.end()) {
            it->second++;
        } else {
            tabla[id] = 1;
            ids.push_back(id);
        }
    }

    // Recorremos los ids guardando los 3 con mas apariciones
    int topId[3] = {0, 0, 0};
    int topVeces[3] = {0, 0, 0};

    for (int i = 0; i < static_cast<int>(ids.size()); i++) {
        int actual = ids[i];
        int veces = tabla[actual];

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
