#include <iostream>
#include <string>
#include <vector>
#include <unordered_set>
#include <utility>

using namespace std;

enum class TipoBoton {
    CONCATENAR, // [A]
    MULTIPLICAR,// [*A]
    DIVIDIR,    // [/A]
    REEMPLAZAR, // [A->B]
    OCTAL,      // [oct]
    RETROCESO   // [bksp]
};

struct Boton {
    TipoBoton tipo;
    long long num_a = 0;
    string str_a;
    string str_b;
};

// Parsea una etiqueta de botón con formato "[...]"
Boton parsear_boton(const string& token) {
    string contenido = token;
    if (contenido.size() >= 2 && contenido.front() == '[' && contenido.back() == ']') {
        contenido = contenido.substr(1, contenido.size() - 2);
    }

    if (contenido == "oct") {
        return {TipoBoton::OCTAL, 0, "", ""};
    }
    if (contenido == "bksp") {
        return {TipoBoton::RETROCESO, 0, "", ""};
    }
    if (!contenido.empty() && contenido[0] == '*') {
        return {TipoBoton::MULTIPLICAR, stoll(contenido.substr(1)), "", ""};
    }
    if (!contenido.empty() && contenido[0] == '/') {
        return {TipoBoton::DIVIDIR, stoll(contenido.substr(1)), "", ""};
    }

    std::size_t flecha = contenido.find("->");
    if (flecha != string::npos) {
        return {
            TipoBoton::REEMPLAZAR,
            0,
            contenido.substr(0, flecha),
            contenido.substr(flecha + 2)
        };
    }

    // Si no coincide con ningún operador especial, es concatenación [A]
    return {TipoBoton::CONCATENAR, 0, contenido, ""};
}

// Convierte un entero decimal a los dígitos de su representación octal leídos en base 10
long long convertir_a_octal_decimal(long long x) {
    if (x == 0) {
        return 0;
    }
    long long resultado = 0;
    long long multiplicador = 1;
    while (x > 0) {
        resultado += (x % 8) * multiplicador;
        x /= 8;
        multiplicador *= 10;
    }
    return resultado;
}

// Aplica la operación de un botón sobre el valor actual de la pantalla
long long aplicar_boton(long long valor, const Boton& boton) {
    switch (boton.tipo) {
        case TipoBoton::CONCATENAR: {
            if (valor == 0) {
                return stoll(boton.str_a);
            }
            return stoll(std::to_string(valor) + boton.str_a);
        }
        case TipoBoton::MULTIPLICAR:
            return valor * boton.num_a;

        case TipoBoton::DIVIDIR:
            return (boton.num_a != 0) ? (valor / boton.num_a) : valor;

        case TipoBoton::REEMPLAZAR: {
            string s = to_string(valor);
            size_t pos = 0;
            while ((pos = s.find(boton.str_a, pos)) != string::npos) {
                s.replace(pos, boton.str_a.size(), boton.str_b);
                pos += boton.str_b.size();
            }
            return stoll(s);
        }
        case TipoBoton::OCTAL:
            return convertir_a_octal_decimal(valor);

        case TipoBoton::RETROCESO:
            return valor / 10;
    }
    return valor;
}

int main() {
    vector<Boton> botones;
    string token;

    // Lectura de los botones desde stdin separados por espacios o saltos de línea
    while (cin >> token) {
        botones.push_back(parsear_boton(token));
    }

    if (botones.empty()) {
        cerr << "Error: no se proporcionaron botones en la entrada.\n";
        return 1;
    }

    constexpr int MAX_PULSACIONES = 3;
    unordered_set<long long> visitados;
    vector<long long> frontera_actual = {0};
    visitados.insert(0);

    // Exploración BFS por niveles hasta MAX_PULSACIONES
    for (int paso = 1; paso <= MAX_PULSACIONES; ++paso) {
        vector<long long> siguiente_frontera;

        for (long long actual : frontera_actual) {
            for (const auto& boton : botones) {
                long long siguiente = aplicar_boton(actual, boton);
                if (visitados.insert(siguiente).second) {
                    siguiente_frontera.push_back(siguiente);
                }
            }
        }

        frontera_actual = move(siguiente_frontera);
    }

    long long suma_total = 0;
    for (long long num : visitados) {
        suma_total += num;
    }

    cout << "Numeros distintos alcanzables: " << visitados.size() << '\n';
    cout << "Suma total: " << suma_total << '\n';

    return 0;
} 
