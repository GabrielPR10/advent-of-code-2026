#include <iostream>
#include <string>

using namespace std;

// Calcula el número mínimo de instrucciones necesarias para reproducir un código de barras
int min_instrucciones(const string& codigo) {
    const int n = static_cast<int>(codigo.size());

    // Probamos longitudes candidatas de patrón k desde 1 hasta n
    for (int k = 1; k <= n; ++k) {
        bool valido = true;

        // Verificamos cada posición r del patrón cíclico (clases de resto módulo k)
        for (int r = 0; r < k && valido; ++r) {
            char color_fijado = '?';

            for (int i = r; i < n; i += k) {
                if (codigo[i] == '?') {
                    continue; // El comodín se adapta al color que necesitemos
                }

                if (color_fijado == '?') {
                    color_fijado = codigo[i]; // Primer color conocido en esta clase
                } else if (codigo[i] != color_fijado) {
                    valido = false; // Conflicto entre dos posiciones congruentes
                    break;
                }
            }
        }

        if (valido) {
            return k;
        }
    }

    return n;
}

int main() {
    string codigo;
    long long total_instrucciones = 0;
    long long num_codigos = 0;

    // Lectura palabra a palabra desde stdin (ignora saltos de línea y espacios)
    while (cin >> codigo) {
        total_instrucciones += min_instrucciones(codigo);
        ++num_codigos;
    }

    cout << "Codigos de barras procesados: " << num_codigos << '\n';
    cout << "Total minimo de instrucciones: " << total_instrucciones << '\n';

    return 0;
} 
