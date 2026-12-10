#include <iostream>
#include <string>
#include <algorithm>

using namespace std;

string extraer_valor(const string& linea) {
    size_t pos = linea.find(':');
    if (pos == string::npos) {
        return linea;
    }
    pos++;
    while (pos < linea.size() && linea[pos] == ' ') {
        pos++;
    }
    return linea.substr(pos);
}

int main() {
    string linea_seed, linea_inicio, linea_longitud;

    if (!getline(cin, linea_seed) ||
        !getline(cin, linea_inicio) ||
        !getline(cin, linea_longitud)) {
        cerr << "Error: formato de entrada incompleto.\n";
        return 1;
    }

    string cadena = extraer_valor(linea_seed);
    if (!cadena.empty() && cadena.back() == '\r') {
        cadena.pop_back();
    }

    size_t inicio = stoull(extraer_valor(linea_inicio));
    size_t longitud = stoull(extraer_valor(linea_longitud));

    // Posición mínima necesaria (inicio está en base 1)
    size_t longitud_objetivo = (inicio - 1) + longitud;

    size_t paso = 1;
    while (cadena.size() < longitud_objetivo) {
        // En el paso N se toman N letras empezando en la N-ésima (índice N - 1)
        string fragmento = cadena.substr(paso - 1, paso);
        reverse(fragmento.begin(), fragmento.end());
        cadena += fragmento;
        paso++;
    }

    string password = cadena.substr(inicio - 1, longitud);
    cout << "Password: " << password << '\n';

    return 0;
} 
