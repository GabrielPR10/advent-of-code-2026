#include <iostream>
#include <fstream>
#include <string>
#include <cstdio>
#include "HashTable.h"
#include "BSNode.h"
using namespace std;

const int M = 4001;       // tamano de la tabla hash

class Punto {
    public:
        long long x, y;
};

// Una instruccion del fichero
class Regla {
    public:
        string nombre;
        char tipo;                // 'H' = "is at", 'D' = "from", 'M' = "between"
        long long x, y;           // coordenada (H) o desplazamiento (D)
        string hijo1, hijo2;

        Regla() {
            tipo = 'H';
            x = 0;
            y = 0;
        }
};

// Contenido de cada nodo del arbol
class Dato {
    public:
        char tipo;
        long long x, y;

        Dato() {
            tipo = 'H';
            x = 0;
            y = 0;
        }

        Dato(char tipo, long long x, long long y) {
            this->tipo = tipo;
            this->x = x;
            this->y = y;
        }
};

class ArbolReglas {

    private:
        HashTable<Regla>* tabla;
        ListLinked<string> camino;    // nombres que se estan resolviendo
        BSNode<Dato>* raiz;

        // Un nombre puede tener varias reglas: se guardan con la key "nombre#k"
        string clave(string nombre, int k) {
            return nombre + "#" + to_string(k);
        }

        // Postorden: se borran los hijos antes que el padre
        void delete_cascade(BSNode<Dato>* n) {
            if (n != nullptr) {
                delete_cascade(n->left);
                delete_cascade(n->right);
                delete n;
            }
        }

        // Construye el arbol de un nombre probando sus reglas hasta que una funcione
        BSNode<Dato>* construir_nodo(string nombre) {
            // Si ya lo estamos resolviendo hay un ciclo
            if (camino.search(nombre) != -1) {
                return nullptr;
            }
            camino.append(nombre);

            BSNode<Dato>* resultado = nullptr;
            int k = 0;
            bool hayMas = true;
            while (hayMas && resultado == nullptr) {
                Regla r;
                try {
                    r = tabla->search(clave(nombre, k));
                } catch (runtime_error &e) {
                    hayMas = false;
                }
                if (hayMas) {
                    if (r.tipo == 'H') {
                        resultado = new BSNode<Dato>(Dato('H', r.x, r.y));
                    } else if (r.tipo == 'D') {
                        BSNode<Dato>* izq = construir_nodo(r.hijo1);
                        if (izq != nullptr) {
                            resultado = new BSNode<Dato>(Dato('D', r.x, r.y), izq);
                        }
                    } else {
                        BSNode<Dato>* izq = construir_nodo(r.hijo1);
                        if (izq != nullptr) {
                            BSNode<Dato>* der = construir_nodo(r.hijo2);
                            if (der != nullptr) {
                                resultado = new BSNode<Dato>(Dato('M', 0, 0), izq, der);
                            } else {
                                delete_cascade(izq);
                            }
                        }
                    }
                    k++;
                }
            }

            camino.remove(camino.size() - 1);
            return resultado;
        }

        // Recorrido en postorden: primero los hijos y luego el nodo
        Punto evaluar(BSNode<Dato>* n) {
            Punto p;
            if (n->elem.tipo == 'H') {
                p.x = n->elem.x;
                p.y = n->elem.y;
                return p;
            }
            Punto a = evaluar(n->left);
            if (n->elem.tipo == 'D') {
                p.x = a.x + n->elem.x;
                p.y = a.y + n->elem.y;
                return p;
            }
            Punto b = evaluar(n->right);
            p.x = (a.x + b.x) / 2;
            p.y = (a.y + b.y) / 2;
            return p;
        }

    public:
        ArbolReglas() {
            tabla = new HashTable<Regla>(M);
            raiz = nullptr;
        }

        ~ArbolReglas() {
            delete_cascade(raiz);
            delete tabla;
        }

        void agregar(Regla r) {
            int k = 0;
            bool existe = true;
            while (existe) {
                try {
                    tabla->search(clave(r.nombre, k));
                    k++;
                } catch (runtime_error &e) {
                    existe = false;
                }
            }
            tabla->insert(clave(r.nombre, k), r);
        }

        // Devuelve false si no se puede resolver el nombre
        bool construir(string nombre) {
            raiz = construir_nodo(nombre);
            return raiz != nullptr;
        }

        Punto evaluar() {
            return evaluar(raiz);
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
        fichero >> palabra;               // "is"
        fichero >> dato;                  // "at", "between" o "dx,dy"
        if (dato == "at") {
            r.tipo = 'H';
            fichero >> dato;              // "x,y"
            sscanf(dato.c_str(), "%lld,%lld", &r.x, &r.y);
        } else if (dato == "between") {
            r.tipo = 'M';
            fichero >> r.hijo1;
            fichero >> palabra;           // "and"
            fichero >> r.hijo2;
        } else {
            r.tipo = 'D';
            sscanf(dato.c_str(), "%lld,%lld", &r.x, &r.y);
            fichero >> palabra;           // "from"
            fichero >> r.hijo1;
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
