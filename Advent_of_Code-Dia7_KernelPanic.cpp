#include <iostream>
#include <string>
#include <sstream>
#include <vector>
#include <unordered_map>

using namespace std;

struct Punto {
    long long x;
    long long y;
};

enum class TipoRegla {
    DIRECTA,
    RELATIVA,
    PUNTO_MEDIO
};

struct Regla {
    TipoRegla tipo;
    string destino;
    long long dx = 0;
    long long dy = 0;
    string dep1;
    string dep2;
    bool aplicada = false;
};

Punto parsear_par(const string& texto) {
    size_t coma = texto.find(',');
    long long x = stoll(texto.substr(0, coma));
    long long y = stoll(texto.substr(coma + 1));
    return {x, y};
}

int main() {
    vector<Regla> reglas;
    unordered_map<string, Punto> conocidos;
    unordered_map<string, vector<size_t>> dependientes;
    vector<string> cola;

    string linea;
    while (getline(cin, linea)) {
        stringstream ss(linea);
        vector<string> tokens;
        string tok;
        while (ss >> tok) {
            tokens.push_back(tok);
        }

        if (tokens.size() < 4) {
            continue;
        }

        Regla r;
        r.destino = tokens[0];

        if (tokens[2] == "at" && tokens.size() == 4) {
            // Formato: X is at 123,456
            r.tipo = TipoRegla::DIRECTA;
            Punto p = parsear_par(tokens[3]);
            r.dx = p.x;
            r.dy = p.y;
            r.aplicada = true;

            if (conocidos.find(r.destino) == conocidos.end()) {
                conocidos[r.destino] = p;
                cola.push_back(r.destino);
            }
            reglas.push_back(r);
        } else if (tokens[3] == "from" && tokens.size() == 5) {
            // Formato: Y is -2,+8 from X
            r.tipo = TipoRegla::RELATIVA;
            Punto offset = parsear_par(tokens[2]);
            r.dx = offset.x;
            r.dy = offset.y;
            r.dep1 = tokens[4];

            size_t idx = reglas.size();
            reglas.push_back(r);
            dependientes[r.dep1].push_back(idx);
        } else if (tokens[2] == "between" && tokens.size() == 6) {
            // Formato: Z is between X and Y
            r.tipo = TipoRegla::PUNTO_MEDIO;
            r.dep1 = tokens[3];
            r.dep2 = tokens[5];

            size_t idx = reglas.size();
            reglas.push_back(r);
            dependientes[r.dep1].push_back(idx);
            dependientes[r.dep2].push_back(idx);
        }
    }

    // Propagación dirigida por dependencias (BFS)
    size_t frente = 0;
    while (frente < cola.size()) {
        string actual = cola[frente++];
        if (actual == "SHOVEL") {
            break;
        }

        auto it = dependientes.find(actual);
        if (it == dependientes.end()) {
            continue;
        }

        for (size_t idx : it->second) {
            Regla& r = reglas[idx];
            if (r.aplicada || conocidos.find(r.destino) != conocidos.end()) {
                continue;
            }

            if (r.tipo == TipoRegla::RELATIVA) {
                Punto base = conocidos[r.dep1];
                conocidos[r.destino] = {base.x + r.dx, base.y + r.dy};
                r.aplicada = true;
                cola.push_back(r.destino);
            } else if (r.tipo == TipoRegla::PUNTO_MEDIO) {
                auto it1 = conocidos.find(r.dep1);
                auto it2 = conocidos.find(r.dep2);
                if (it1 != conocidos.end() && it2 != conocidos.end()) {
                    conocidos[r.destino] = {
                        (it1->second.x + it2->second.x) / 2,
                        (it1->second.y + it2->second.y) / 2
                    };
                    r.aplicada = true;
                    cola.push_back(r.destino);
                }
            }
        }
    }

    auto it_shovel = conocidos.find("SHOVEL");
    if (it_shovel != conocidos.end()) {
        cout << "Coordenadas de SHOVEL: " << it_shovel->second.x << "," << it_shovel->second.y << '\n';
    } else {
        cerr << "Error: no se pudieron determinar las coordenadas de SHOVEL.\n";
        return 1;
    }

    return 0;
} 
