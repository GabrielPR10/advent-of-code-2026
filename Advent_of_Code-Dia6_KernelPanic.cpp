#include <iostream>
#include <string>
#include <sstream>
#include <vector>
#include <queue>
#include <unordered_map>
#include <unordered_set>
#include <cmath>

using namespace std;

// Calcula la distancia mínima (en número de cables) desde 'inicio' al resto de luces mediante BFS
unordered_map<int, int> calcular_distancias(
    int inicio,
    const unordered_map<int, unordered_set<int>>& grafo) {

    unordered_map<int, int> dist;
    queue<int> cola;

    dist[inicio] = 0;
    cola.push(inicio);

    while (!cola.empty()) {
        int actual = cola.front();
        cola.pop();

        int d_actual = dist[actual];
        for (int vecino : grafo.at(actual)) {
            if (dist.find(vecino) == dist.end()) {
                dist[vecino] = d_actual + 1;
                cola.push(vecino);
            }
        }
    }

    return dist;
}

int main() {
    unordered_map<int, unordered_set<int>> grafo;
    string linea;

    // Lectura del manual de conexiones línea a línea
    while (getline(cin, linea)) {
        if (!linea.empty() && linea.back() == '\r') {
            linea.pop_back();
        }
        if (linea.empty()) {
            continue;
        }

        size_t guion = linea.find('-');
        if (guion == string::npos) {
            continue;
        }

        int origen = stoi(linea.substr(0, guion));
        grafo[origen]; // Asegura que el vértice exista en el grafo

        stringstream ss(linea.substr(guion + 1));
        string vecino_str;
        while (getline(ss, vecino_str, ',')) {
            if (!vecino_str.empty()) {
                int destino = stoi(vecino_str);
                // Conexión bidireccional
                grafo[origen].insert(destino);
                grafo[destino].insert(origen);
            }
        }
    }

    const int total_luces = static_cast<int>(grafo.size());
    if (total_luces == 0) {
        cerr << "Error: el manual de entrada está vacío.\n";
        return 1;
    }

    // Deducimos el lado N de la cuadrícula N x N
    const int lado = static_cast<int>(round(sqrt(total_luces)));
    if (lado * lado != total_luces || lado % 2 == 0) {
        cerr << "Error: el grafo no corresponde a una cuadrícula cuadrada de lado impar.\n";
        return 1;
    }

    // Caso trivial 1x1
    if (lado == 1) {
        cout << "ID de la luz central: " << grafo.begin()->first << '\n';
        return 0;
    }

    // Identificamos las 4 esquinas (únicos vértices con grado 2)
    vector<int> esquinas;
    for (const auto& [id, vecinos] : grafo) {
        if (vecinos.size() == 2) {
            esquinas.push_back(id);
        }
    }

    if (esquinas.size() != 4) {
        cerr << "Error: no se encontraron exactamente 4 esquinas en la cuadrícula.\n";
        return 1;
    }

    // 1. Primer BFS desde una esquina cualquiera c1
    int c1 = esquinas[0];
    unordered_map<int, int> dist1 = calcular_distancias(c1, grafo);

    // 2. Buscamos una esquina adyacente c2 (situada a distancia N - 1 de c1)
    int c2 = -1;
    for (int esq : esquinas) {
        if (esq != c1 && dist1[esq] == lado - 1) {
            c2 = esq;
            break;
        }
    }

    if (c2 == -1) {
        cerr << "Error: no se encontró una esquina adyacente válida.\n";
        return 1;
    }

    // 3. Segundo BFS desde c2
    unordered_map<int, int> dist2 = calcular_distancias(c2, grafo);

    // 4. Localizamos el único nodo a distancia (N - 1) tanto de c1 como de c2
    int luz_central = -1;
    for (const auto& [id, _] : grafo) {
        if (dist1[id] == lado - 1 && dist2[id] == lado - 1) {
            luz_central = id;
            break;
        }
    }

    cout << "Dimensiones de la cuadrícula: " << lado << " x " << lado << " (" << total_luces << " luces)\n";
    cout << "ID de la luz central: " << luz_central << '\n';

    return 0;
} 
