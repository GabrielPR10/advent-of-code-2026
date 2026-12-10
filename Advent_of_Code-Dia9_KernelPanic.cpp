#include <iostream>
#include <string>
#include <vector>
#include <queue>
#include <utility>

using namespace std;

// Direcciones: 0 = Arriba, 1 = Abajo, 2 = Izquierda, 3 = Derecha
constexpr int DR[4] = {-1, 1, 0, 0};
constexpr int DC[4] = {0, 0, -1, 1};
constexpr int OPUESTO[4] = {1, 0, 3, 2};

// Devuelve true si una pista conocida conecta en la dirección 'dir'
bool conecta_en(char pieza, int dir) {
    switch (pieza) {
        case '|': return dir == 0 || dir == 1; // Arriba, Abajo
        case '-': return dir == 2 || dir == 3; // Izquierda, Derecha
        case 'F': return dir == 1 || dir == 3; // Abajo, Derecha
        case '7': return dir == 1 || dir == 2; // Abajo, Izquierda
        case 'L': return dir == 0 || dir == 3; // Arriba, Derecha
        case 'J': return dir == 0 || dir == 2; // Arriba, Izquierda
        default:  return false;
    }
}

// Convierte una máscara de exactamente 2 direcciones activas en su carácter de pista
char mascara_a_pieza(int mask) {
    switch (mask) {
        case (1 << 0) | (1 << 1): return '|';
        case (1 << 2) | (1 << 3): return '-';
        case (1 << 1) | (1 << 3): return 'F';
        case (1 << 1) | (1 << 2): return '7';
        case (1 << 0) | (1 << 3): return 'L';
        case (1 << 0) | (1 << 2): return 'J';
        default:                  return '.';
    }
}

// Devuelve el tiempo base de impresión en microsegundos de cada tipo de pista
long long tiempo_base(char pieza) {
    switch (pieza) {
        case '|': return 2;
        case '-': return 3;
        case 'F': return 5;
        case '7': return 7;
        case 'L': return 11;
        case 'J': return 13;
        default:  return 0; // '#' y '.' no suman tiempo
    }
}

// Intenta deducir una celda dañada '.' a partir de sus 4 vecinos inmediatos
char deducir_celda(int r, int c, const vector<string>& tablero) {
    const int filas = static_cast<int>(tablero.size());
    const int cols = static_cast<int>(tablero[0].size());

    int obligatorio = 0; // Bitmask de direcciones que DEBEN conectar
    int prohibido = 0;   // Bitmask de direcciones que NO PUEDEN conectar

    for (int d = 0; d < 4; ++d) {
        int nr = r + DR[d];
        int nc = c + DC[d];

        if (nr < 0 || nr >= filas || nc < 0 || nc >= cols || tablero[nr][nc] == '#') {
            prohibido |= (1 << d);
        } else if (tablero[nr][nc] != '.') {
            if (conecta_en(tablero[nr][nc], OPUESTO[d])) {
                obligatorio |= (1 << d);
            } else {
                prohibido |= (1 << d);
            }
        }
    }

    int num_obligatorios = __builtin_popcount(obligatorio);
    int num_prohibidos = __builtin_popcount(prohibido);

    if (num_obligatorios == 2) {
        return mascara_a_pieza(obligatorio);
    }
    if (num_prohibidos == 2) {
        // Las 2 direcciones no prohibidas son obligatorias
        return mascara_a_pieza(15 ^ prohibido);
    }

    return '.';
}

int main() {
    vector<string> tablero;
    string linea;

    // Lectura del esquema de la placa desde stdin
    while (getline(cin, linea)) {
        if (!linea.empty() && linea.back() == '\r') {
            linea.pop_back();
        }
        if (!linea.empty()) {
            tablero.push_back(linea);
        }
    }

    if (tablero.empty()) {
        cerr << "Error: el esquema de entrada está vacío.\n";
        return 1;
    }

    const int filas = static_cast<int>(tablero.size());
    const int cols = static_cast<int>(tablero[0].size());

    // Inicializamos la cola con todas las celdas dañadas '.'
    queue<pair<int, int>> cola;
    vector<vector<bool>> en_cola(filas, vector<bool>(cols, false));

    for (int r = 0; r < filas; ++r) {
        for (int c = 0; c < cols; ++c) {
            if (tablero[r][c] == '.') {
                cola.push({r, c});
                en_cola[r][c] = true;
            }
        }
    }

    // Propagación en cascada hasta que no sea posible deducir más pistas
    while (!cola.empty()) {
        auto [r, c] = cola.front();
        cola.pop();
        en_cola[r][c] = false;

        if (tablero[r][c] != '.') {
            continue;
        }

        char deducida = deducir_celda(r, c, tablero);
        if (deducida != '.') {
            tablero[r][c] = deducida;

            // Notificamos a las celdas dañadas adyacentes para reevaluarlas
            for (int d = 0; d < 4; ++d) {
                int nr = r + DR[d];
                int nc = c + DC[d];
                if (nr >= 0 && nr < filas && nc >= 0 && nc < cols &&
                    tablero[nr][nc] == '.' && !en_cola[nr][nc]) {
                    cola.push({nr, nc});
                    en_cola[nr][nc] = true;
                }
            }
        }
    }

    // Cálculo del tiempo total de impresión en microsegundos
    long long tiempo_total = 0;
    long long pistas_conocidas = 0;

    for (int r = 0; r < filas; ++r) {
        for (int c = 0; c < cols; ++c) {
            long long base = tiempo_base(tablero[r][c]);
            if (base > 0) {
                long long factor_posicion = 1LL + r + 1000LL * c;
                tiempo_total += base * factor_posicion;
                ++pistas_conocidas;
            }
        }
    }

    cout << "Dimensiones de la placa: " << filas << " x " << cols << '\n';
    cout << "Pistas identificadas en total: " << pistas_conocidas << '\n';
    cout << "Tiempo total de impresion: " << tiempo_total << " microsegundos\n";

    return 0;
} 
