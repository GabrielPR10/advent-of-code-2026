#include <iostream>
#include <fstream>
#include <cstring>
#include <cstdio>
using namespace std;

const int MAXR = 5000;    // maximo de instrucciones del fichero
const int M = 4001;       // tamano de la tabla hash
const int MAXD = 2000;    // profundidad maxima de la recursion

struct Punto {
    long long x, y;
};

// Una instruccion del fichero
struct Regla {
    char nombre[20];
    char tipo;                // 'H' = "is at", 'D' = "from", 'M' = "between"
    long long x, y;           // coordenada (H) o desplazamiento (D)
    char hijo1[20], hijo2[20];
    int sig;                  
};

struct Nodo {
    char tipo;
    long long x, y;
    Nodo *izq, *der;
};

Regla reglas[MAXR];
int nReglas = 0;
int cabeza[M];                // primera regla de cada celda de la tabla hash (-1 = vacia)

char camino[MAXD][20];        // nombres que se estan resolviendo
int prof = 0;

// Funcion hash para cadenas (codigo posicional)
int funcionHash(const char* s) {
    int h = 0;
    for (int i = 0; s[i] != '\0'; i++)
        h = (h * 31 + s[i]) % M;
    return h;
}

Nodo* crearNodo(char tipo, long long x, long long y, Nodo* izq, Nodo* der) {
    Nodo* n = new Nodo;
    n->tipo = tipo;
    n->x = x;
    n->y = y;
    n->izq = izq;
    n->der = der;
    return n;
}

// Postorden: se borran los hijos antes que el padre
void borrar(Nodo* raiz) {
    if (raiz == NULL) return;
    borrar(raiz->izq);
    borrar(raiz->der);
    delete raiz;
}

// Construye el arbol de un nombre probando sus reglas hasta que una funcione
Nodo* construir(const char* nombre) {
    // Si ya lo estamos resolviendo hay un ciclo
    for (int i = 0; i < prof; i++)
        if (strcmp(camino[i], nombre) == 0) return NULL;

    strcpy(camino[prof], nombre);
    prof++;

    Nodo* resultado = NULL;
    int i = cabeza[funcionHash(nombre)];
    while (i != -1 && resultado == NULL) {
        Regla& r = reglas[i];
        if (strcmp(r.nombre, nombre) == 0) {
            if (r.tipo == 'H') {
                resultado = crearNodo('H', r.x, r.y, NULL, NULL);
            } else if (r.tipo == 'D') {
                Nodo* izq = construir(r.hijo1);
                if (izq != NULL)
                    resultado = crearNodo('D', r.x, r.y, izq, NULL);
            } else {
                Nodo* izq = construir(r.hijo1);
                if (izq != NULL) {
                    Nodo* der = construir(r.hijo2);
                    if (der != NULL)
                        resultado = crearNodo('M', 0, 0, izq, der);
                    else
                        borrar(izq);
                }
            }
        }
        i = r.sig;
    }

    prof--;
    return resultado;
}

// Recorrido en postorden: primero los hijos y luego el nodo
Punto evaluar(Nodo* raiz) {
    Punto p;
    if (raiz->tipo == 'H') {
        p.x = raiz->x;
        p.y = raiz->y;
        return p;
    }
    Punto a = evaluar(raiz->izq);
    if (raiz->tipo == 'D') {
        p.x = a.x + raiz->x;
        p.y = a.y + raiz->y;
        return p;
    }
    Punto b = evaluar(raiz->der);
    p.x = (a.x + b.x) / 2;
    p.y = (a.y + b.y) / 2;
    return p;
}

int main() {
    ifstream fichero("input.txt");
    if (!fichero.is_open()) {
        cout << "No se pudo abrir input.txt" << endl;
        return 1;
    }

    char nombre[20], palabra[20], dato[30];
    while (fichero >> nombre) {
        fichero >> palabra;               // "is"
        fichero >> dato;                  // "at", "between" o "dx,dy"
        Regla& r = reglas[nReglas];
        strcpy(r.nombre, nombre);
        r.x = 0;
        r.y = 0;
        if (strcmp(dato, "at") == 0) {
            r.tipo = 'H';
            fichero >> dato;              // "x,y"
            sscanf(dato, "%lld,%lld", &r.x, &r.y);
        } else if (strcmp(dato, "between") == 0) {
            r.tipo = 'M';
            fichero >> r.hijo1;
            fichero >> palabra;           // "and"
            fichero >> r.hijo2;
        } else {
            r.tipo = 'D';
            sscanf(dato, "%lld,%lld", &r.x, &r.y);
            fichero >> palabra;           // "from"
            fichero >> r.hijo1;
        }
        nReglas++;
    }
    fichero.close();

    for (int i = 0; i < M; i++) cabeza[i] = -1;
    for (int i = nReglas - 1; i >= 0; i--) {
        int h = funcionHash(reglas[i].nombre);
        reglas[i].sig = cabeza[h];
        cabeza[h] = i;
    }

    Nodo* raiz = construir("SHOVEL");
    if (raiz == NULL) {
        cout << "No se pudo calcular SHOVEL" << endl;
        return 1;
    }

    Punto p = evaluar(raiz);
    cout << "Coordenadas de SHOVEL: " << p.x << "," << p.y << endl;

    borrar(raiz);
    return 0;
} 
