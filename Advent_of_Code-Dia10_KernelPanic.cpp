#include <iostream>
#include <cstring>
using namespace std;

const int MAXF = 100;      // filas maximas de una region
const int MAXC = 200;      // columnas maximas de una region
const int INF = 1000000000;

const int dfil[4] = {-1, 1, 0, 0};
const int dcol[4] = {0, 0, -1, 1};

// Una region del laberinto
class Laberinto {

    private:
        char mapa[MAXF][MAXC];
        int filas, cols;
        int dist[MAXF][MAXC];
        int colaF[MAXF * MAXC];    // cola del BFS
        int colaC[MAXF * MAXC];

        // Recorrido en anchura: distancia minima desde (f0, c0) a cada celda
        void bfs(int f0, int c0) {
            for (int f = 0; f < filas; f++)
                for (int c = 0; c < cols; c++)
                    dist[f][c] = INF;

            int inicio = 0, fin = 0;
            dist[f0][c0] = 0;
            colaF[fin] = f0;
            colaC[fin] = c0;
            fin++;

            while (inicio < fin) {
                int f = colaF[inicio];
                int c = colaC[inicio];
                inicio++;
                for (int d = 0; d < 4; d++) {
                    int nf = f + dfil[d];
                    int nc = c + dcol[d];
                    if (nf >= 0 && nf < filas && nc >= 0 && nc < cols &&
                        mapa[nf][nc] != '#' && dist[nf][nc] == INF) {
                        dist[nf][nc] = dist[f][c] + 1;
                        colaF[fin] = nf;
                        colaC[fin] = nc;
                        fin++;
                    }
                }
            }
        }

    public:
        Laberinto() {
            filas = 0;
            cols = 0;
        }

        bool agregar_fila(char* linea, int n) {
            if (filas >= MAXF || n >= MAXC || (filas > 0 && n != cols))
                return false;
            strcpy(mapa[filas], linea);
            cols = n;
            filas++;
            return true;
        }

        int num_filas() {
            return filas;
        }

        void vaciar() {
            filas = 0;
        }

        // Cada robot solo alcanza un refugio: se suman las distancias a ese refugio
        long long resolver() {
            long long total = 0;
            for (int f = 0; f < filas; f++) {
                for (int c = 0; c < cols; c++) {
                    if (mapa[f][c] == '@') {
                        bfs(f, c);
                        int minimo = INF;
                        for (int i = 0; i < filas; i++)
                            for (int j = 0; j < cols; j++)
                                if (mapa[i][j] == 'S' && dist[i][j] < minimo)
                                    minimo = dist[i][j];
                        total += minimo;
                    }
                }
            }
            return total;
        }
};

int main() {
    Laberinto lab;
    char linea[MAXC];
    long long producto = 1;
    int numRegion = 0;

    while (cin.getline(linea, MAXC)) {
        int n = strlen(linea);
        if (n > 0 && linea[n - 1] == '\r') {
            linea[n - 1] = '\0';
            n--;
        }

        if (n > 0) {
            if (!lab.agregar_fila(linea, n)) {
                cerr << "Region no valida: supera los limites o tiene filas de distinta longitud." << endl;
                return 1;
            }
        } else if (lab.num_filas() > 0) {
            long long pasos = lab.resolver();
            numRegion++;
            cout << "Region " << numRegion << ": " << pasos << " instrucciones" << endl;
            producto *= pasos;
            lab.vaciar();
        }
    }
    if (cin.fail() && !cin.eof()) {
        cerr << "Una fila supera el maximo de " << MAXC - 1 << " caracteres." << endl;
        return 1;
    }

    // Ultima region
    if (lab.num_filas() > 0) {
        long long pasos = lab.resolver();
        numRegion++;
        cout << "Region " << numRegion << ": " << pasos << " instrucciones" << endl;
        producto *= pasos;
    }

    cout << "Producto total: " << producto << endl;
    return 0;
} 
