#include <iostream>
#include <cstring>
using namespace std;

const int MAXF = 100;      // filas maximas de una region
const int MAXC = 200;      // columnas maximas de una region
const int MAXN = 30;       // robots maximos de una region
const int INF = 1000000000;

const int dfil[4] = {-1, 1, 0, 0};
const int dcol[4] = {0, 0, -1, 1};

char mapa[MAXF][MAXC];
int filas, cols;

int dist[MAXF][MAXC];
int colaF[MAXF * MAXC];    // cola del BFS
int colaC[MAXF * MAXC];

int nRobots, nRefugios;
int robotF[MAXN], robotC[MAXN];
int refugioF[MAXN], refugioC[MAXN];
int coste[MAXN][MAXN];     // coste[i][j] = pasos del robot i al refugio j

bool usado[MAXN];          // refugios ya ocupados
long long cota[MAXN + 1];  // cota[i] = suma de lo minimo que necesitan los robots i..n-1
long long mejor;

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

// Backtracking: asigna un refugio distinto a cada robot buscando el coste minimo
void asignar(int robot, long long costeActual) {
    // Poda: ni siquiera en el mejor caso mejoramos la mejor solucion
    if (costeActual + cota[robot] >= mejor) return;

    if (robot == nRobots) {
        mejor = costeActual;
        return;
    }

    for (int j = 0; j < nRefugios; j++) {
        if (!usado[j] && coste[robot][j] < INF) {
            usado[j] = true;
            asignar(robot + 1, costeActual + coste[robot][j]);
            usado[j] = false;
        }
    }
}

long long resolverRegion() {
    nRobots = 0;
    nRefugios = 0;
    for (int f = 0; f < filas; f++) {
        for (int c = 0; c < cols; c++) {
            if (mapa[f][c] == '@') {
                robotF[nRobots] = f;
                robotC[nRobots] = c;
                nRobots++;
            }
            if (mapa[f][c] == 'S') {
                refugioF[nRefugios] = f;
                refugioC[nRefugios] = c;
                nRefugios++;
            }
        }
    }

    // Distancia de cada robot a cada refugio
    for (int i = 0; i < nRobots; i++) {
        bfs(robotF[i], robotC[i]);
        for (int j = 0; j < nRefugios; j++)
            coste[i][j] = dist[refugioF[j]][refugioC[j]];
    }

    // cota[i]: lo minimo que costaria colocar a los robots i..n-1
    cota[nRobots] = 0;
    for (int i = nRobots - 1; i >= 0; i--) {
        int minimo = INF;
        for (int j = 0; j < nRefugios; j++)
            if (coste[i][j] < minimo) minimo = coste[i][j];
        cota[i] = cota[i + 1] + minimo;
    }

    for (int j = 0; j < nRefugios; j++) usado[j] = false;
    mejor = INF;
    asignar(0, 0);
    return mejor;
}

int main() {
    char linea[MAXC];
    long long producto = 1;
    int numRegion = 0;
    filas = 0;

    while (cin.getline(linea, MAXC)) {
        int n = strlen(linea);
        if (n > 0 && linea[n - 1] == '\r') {
            linea[n - 1] = '\0';
            n--;
        }

        if (n > 0) {
            strcpy(mapa[filas], linea);
            cols = n;
            filas++;
        } else if (filas > 0) {
            long long pasos = resolverRegion();
            numRegion++;
            cout << "Region " << numRegion << ": " << pasos << " instrucciones" << endl;
            producto *= pasos;
            filas = 0;
        }
    }
    // Ultima region
    if (filas > 0) {
        long long pasos = resolverRegion();
        numRegion++;
        cout << "Region " << numRegion << ": " << pasos << " instrucciones" << endl;
        producto *= pasos;
    }

    cout << "Producto total: " << producto << endl;
    return 0;
} 
