#include <iostream>
#include <vector>
#include <unordered_map>
#include <algorithm>
#include <utility>
#include <functional>

using namespace std;

int main() {
    unordered_map<long long, int> frecuencias;
    long long id;

    // Lee todos los IDs de la entrada estándar hasta alcanzar fin de fichero (EOF)
    while (cin >> id) {
        frecuencias[id]++;
    }

    if (frecuencias.size() < 3) {
        cerr << "Error: la lista debe contener al menos 3 IDs distintos.\n";
        return 1;
    }

    vector<pair<int, long long>> ranking;
    ranking.reserve(frecuencias.size());

    // Invertimos cada par a (frecuencia, id) para ordenar directamente por frecuencia
    for (const auto& entrada : frecuencias) {
        ranking.emplace_back(entrada.second, entrada.first);
    }

    // Coloca únicamente los 3 pares con mayor frecuencia al principio del vector
    partial_sort(ranking.begin(), ranking.begin() + 3, ranking.end(), greater<pair<int, long long>>());

    // Uso de long long (64 bits) para evitar desbordamiento al multiplicar IDs grandes
    long long resultado = 1;
    cout << "Top 3 IDs mas frecuentes:\n";
    for (int i = 0; i < 3; ++i) {
        cout << "  " << (i + 1) << ". ID " << ranking[i].second << " -> " << ranking[i].first << " apariciones\n";
        resultado *= ranking[i].second;
    }

    cout << "\nProducto final: " << resultado << '\n';

    return 0;
} 
