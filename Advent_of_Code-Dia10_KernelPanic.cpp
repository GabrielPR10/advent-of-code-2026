#include <iostream>
#include <string>
#include <vector>
#include <queue>
#include <utility>

using namespace std;

constexpr int DR[4] = {-1, 1, 0, 0};
constexpr int DC[4] = {0, 0, -1, 1};
constexpr long long INF = 1e15;

// Calcula las distancias mínimas desde un origen (sr, sc) a todas las celdas alcanzables
vector<vector<long long>> bfs_distancias(
    int sr, int sc,
    const vector<string>& mapa) {

    const int filas = static_cast<int>(mapa.size());
    const int cols = static_cast<int>(mapa[0].size());

    vector<vector<long long>> dist(filas, vector<long long>(cols, INF));
    queue<pair<int, int>> cola;

    dist[sr][sc] = 0;
    cola.push({sr, sc});

    while (!cola.empty()) {
        auto [r, c] = cola.front();
        cola.pop();

        long long d_actual = dist[r][c];
        for (int d = 0; d < 4; ++d) {
            int nr = r + DR[d];
            int nc = c + DC[d];

            if (nr >= 0 && nr < filas && nc >= 0 && nc < cols &&
                mapa[nr][nc] != '#' && dist[nr][nc] == INF) {
                dist[nr][nc] = d_actual + 1;
                cola.push({nr, nc});
            }
        }
    }

    return dist;
}

// Algoritmo Húngaro (Kuhn-Munkres) para asignación de coste mínimo (n <= m)
long long asignacion_minima(const vector<vector<long long>>& coste) {
    const int n = static_cast<int>(coste.size());
    if (n == 0) {
        return 0;
    }
    const int m = static_cast<int>(coste[0].size());

    vector<long long> u(n + 1, 0), v(m + 1, 0);
    vector<int> p(m + 1, 0), way(m + 1, 0);

    for (int i = 1; i <= n; ++i) {
        p[0] = i;
        int j0 = 0;
        vector<long long> minv(m + 1, INF);
        vector<bool> usado(m + 1, false);

        do {
            usado[j0] = true;
            int i0 = p[j0];
            long long delta = INF;
            int j1 = 0;

            for (int j = 1; j <= m; ++j) {
                if (!usado[j]) {
                    long long cur = coste[i0 - 1][j - 1] - u[i0] - v[j];
                    if (cur < minv[j]) {
                        minv[j] = cur;
                        way[j] = j0;
                    }
                    if (minv[j] < delta) {
                        delta = minv[j];
                        j1 = j;
                    }
                }
            }

            for (int j = 0; j <= m; ++j) {
                if (usado[j]) {
                    u[p[j]] += delta;
                    v[j] -= delta;
                } else {
                    minv[j] -= delta;
                }
            }
            j0 = j1;
        } while (p[j0] != 0);

        do {
            int j1 = way[j0];
            p[j0] = p[j1];
            j0 = j1;
        } while (j0 != 0);
    }

    return -v[0];
}

// Resuelve una región individual devolviendo el mínimo total de instrucciones
long long resolver_region(const vector<string>& mapa) {
    vector<pair<int, int>> robots;
    vector<pair<int, int>> refugios;

    const int filas = static_cast<int>(mapa.size());
    const int cols = static_cast<int>(mapa[0].size());

    for (int r = 0; r < filas; ++r) {
        for (int c = 0; c < cols; ++c) {
            if (mapa[r][c] == '@') {
                robots.push_back({r, c});
            } else if (mapa[r][c] == 'S') {
                refugios.push_back({r, c});
            }
        }
    }

    const int num_robots = static_cast<int>(robots.size());
    const int num_refugios = static_cast<int>(refugios.size());

    vector<vector<long long>> coste(num_robots, vector<long long>(num_refugios, INF));

    for (int i = 0; i < num_robots; ++i) {
        auto dist = bfs_distancias(robots[i].first, robots[i].second, mapa);
        for (int j = 0; j < num_refugios; ++j) {
            coste[i][j] = dist[refugios[j].first][refugios[j].second];
        }
    }

    return asignacion_minima(coste);
}

int main() {
    vector<string> region_actual;
    string linea;
    long long producto_total = 1;
    int num_regiones = 0;

    while (getline(cin, linea)) {
        if (!linea.empty() && linea.back() == '\r') {
            linea.pop_back();
        }

        if (linea.empty()) {
            if (!region_actual.empty()) {
                long long pasos = resolver_region(region_actual);
                ++num_regiones;
                cout << "Region " << num_regiones << ": " << pasos << " instrucciones\n";
                producto_total *= pasos;
                region_actual.clear();
            }
        } else {
            region_actual.push_back(linea);
        }
    }

    // Procesamos la última región si el archivo no termina en línea en blanco
    if (!region_actual.empty()) {
        long long pasos = resolver_region(region_actual);
        ++num_regiones;
        cout << "Region " << num_regiones << ": " << pasos << " instrucciones\n";
        producto_total *= pasos;
    }

    cout << "\nProducto total: " << producto_total << '\n';

    return 0;
} 
