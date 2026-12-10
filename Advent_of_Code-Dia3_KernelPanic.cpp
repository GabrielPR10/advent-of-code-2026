#include <iostream>
#include <string>
#include <vector>

using namespace std;

int main() {
    vector<string> mapa;
    string linea;

    // Lectura del mapa fila a fila desde la entrada estándar (stdin)
    while (getline(cin, linea)) {
        // Elimina posible retorno de carro '\r' si el archivo tiene formato Windows (CRLF)
        if (!linea.empty() && linea.back() == '\r') {
            linea.pop_back();
        }
        if (!linea.empty()) {
            mapa.push_back(linea);
        }
    }

    if (mapa.empty()) {
        cerr << "Error: el mapa de entrada está vacío.\n";
        return 1;
    }

    const int filas = static_cast<int>(mapa.size());
    const int cols = static_cast<int>(mapa[0].size());

    // Preprocesamiento: guardamos las columnas con árboles ('#') en cada fila
    vector<vector<int>> arboles_por_fila(filas);
    for (int r = 0; r < filas; ++r) {
        if (static_cast<int>(mapa[r].size()) != cols) {
            cerr << "Error: todas las filas del mapa deben tener la misma longitud.\n";
            return 1;
        }
        for (int c = 0; c < cols; ++c) {
            if (mapa[r][c] == '#') {
                arboles_por_fila[r].push_back(c);
            }
        }
    }

    long long total_cuadrados = 0;

    // Para cada fila r, formamos todos los pares posibles (c1, c2) como borde superior
    for (int r = 0; r < filas; ++r) {
        const auto& arboles = arboles_por_fila[r];
        const int num_arboles = static_cast<int>(arboles.size());

        for (int i = 0; i < num_arboles; ++i) {
            int c1 = arboles[i];
            for (int j = i + 1; j < num_arboles; ++j) {
                int c2 = arboles[j];
                int lado = c2 - c1;

                // Si el borde inferior cae fuera del mapa, los siguientes c2 también saldrán
                if (r + lado >= filas) {
                    break;
                }

                // Verificamos las dos esquinas inferiores en O(1)
                if (mapa[r + lado][c1] == '#' && mapa[r + lado][c2] == '#') {
                    ++total_cuadrados;
                }
            }
        }
    }

    cout << "Dimensiones del mapa: " << filas << " x " << cols << '\n';
    cout << "Total de cuadrados encontrados: " << total_cuadrados << '\n';

    return 0;
} 
