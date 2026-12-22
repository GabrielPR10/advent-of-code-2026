#include <iostream>
#include <fstream>
#include <string>
#include <cstdio>
#include <unordered_map>
#include <vector>
#include <memory>
#include <algorithm>
#include <utility>
using namespace std;

struct Punto {
    long long x, y;
};

// Una instruccion del fichero
struct Regla {
    string nombre;
    char tipo;                // 'H' = "is at", 'D' = "from", 'M' = "between"
    long long x, y;           // coordenada (H) o desplazamiento (D)
    string hijo1, hijo2;

    Regla() : tipo('H'), x(0), y(0) {}
};

// Contenido de cada nodo del arbol
struct Dato {
    char tipo;
    long long x, y;
};

// Nodo propio para no depender de BSNode.h
struct Nodo {
    Dato elem;
    unique_ptr<Nodo> left;
    unique_ptr<Nodo> right;

    explicit Nodo(Dato d) : elem(d) {}
    Nodo(Dato d, unique_ptr<Nodo> izq)
        : elem(d), left(move(izq)) {}
    Nodo(Dato d, unique_ptr<Nodo> izq, unique_ptr<Nodo> der)
        : elem(d), left(move(izq)), right(move(der)) {}
};

class ArbolReglas {
private:
    // Cada nombre puede tener varias reglas, conservadas en orden de lectura.
    unordered_map<string, vector<Regla>> tabla;
    vector<string> camino;
    unique_ptr<Nodo> raiz;

    // Construye el arbol probando las reglas del nombre hasta encontrar una valida.
    unique_ptr<Nodo> construir_nodo(const string& nombre) {
        if (find(camino.begin(), camino.end(), nombre) != camino.end())
            return nullptr;

        auto it = tabla.find(nombre);
        if (it == tabla.end())
            return nullptr;

        camino.push_back(nombre);
        unique_ptr<Nodo> resultado;

        for (const Regla& r : it->second) {
            if (r.tipo == 'H') {
                resultado = make_unique<Nodo>(Dato{'H', r.x, r.y});
            } else if (r.tipo == 'D') {
                unique_ptr<Nodo> hijo = construir_nodo(r.hijo1);
                if (hijo != nullptr)
                    resultado = make_unique<Nodo>(Dato{'D', r.x, r.y}, move(hijo));
            } else {
                unique_ptr<Nodo> izq = construir_nodo(r.hijo1);
                if (izq != nullptr) {
                    unique_ptr<Nodo> der = construir_nodo(r.hijo2);
                    if (der != nullptr)
                        resultado = make_unique<Nodo>(Dato{'M', 0, 0}, move(izq), move(der));
                }
            }

            if (resultado != nullptr)
                break;
        }

        camino.pop_back();
        return resultado;
    }

    // Recorrido en postorden: primero los hijos y luego el nodo.
    Punto evaluar(const Nodo* n) const {
        if (n->elem.tipo == 'H')
            return {n->elem.x, n->elem.y};

        Punto a = evaluar(n->left.get());
        if (n->elem.tipo == 'D')
            return {a.x + n->elem.x, a.y + n->elem.y};

        Punto b = evaluar(n->right.get());
        return {(a.x + b.x) / 2, (a.y + b.y) / 2};
    }

public:
    void agregar(const Regla& r) {
        tabla[r.nombre].push_back(r);
    }

    bool construir(const string& nombre) {
        raiz = construir_nodo(nombre);
        return raiz != nullptr;
    }

    Punto evaluar() const {
        return evaluar(raiz.get());
    }
};

int main() {
    ifstream fichero("input.txt");
    if (!fichero.is_open()) {
        cout << "No se pudo abrir input.txt" << endl;
        return 1;
    }

    ArbolReglas arbol;
    string nombre, palabra, dato;

    while (fichero >> nombre) {
        Regla r;
        r.nombre = nombre;

        if (!(fichero >> palabra >> dato)) {
            cerr << "Instruccion incompleta en input.txt" << endl;
            return 1;
        }

        if (dato == "at") {
            r.tipo = 'H';
            if (!(fichero >> dato) ||
                sscanf(dato.c_str(), "%lld,%lld", &r.x, &r.y) != 2) {
                cerr << "Coordenada no valida para " << nombre << endl;
                return 1;
            }
        } else if (dato == "between") {
            r.tipo = 'M';
            if (!(fichero >> r.hijo1 >> palabra >> r.hijo2) || palabra != "and") {
                cerr << "Regla between no valida para " << nombre << endl;
                return 1;
            }
        } else {
            r.tipo = 'D';
            if (sscanf(dato.c_str(), "%lld,%lld", &r.x, &r.y) != 2 ||
                !(fichero >> palabra >> r.hijo1) || palabra != "from") {
                cerr << "Regla from no valida para " << nombre << endl;
                return 1;
            }
        }
        arbol.agregar(r);
    }
    fichero.close();

    if (!arbol.construir("SHOVEL")) {
        cout << "No se pudo calcular SHOVEL" << endl;
        return 1;
    }

    Punto p = arbol.evaluar();
    cout << "Coordenadas de SHOVEL: " << p.x << "," << p.y << endl;
    return 0;
} 
