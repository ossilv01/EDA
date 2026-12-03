/*
Nombre completo:
DNI:
Usuario del juez:
Puesto de laboratorio:
Qué has conseguido hacer y qué no:
*/

#include <iostream>
#include <stdexcept>
#include <fstream>
#include <sstream>
#include <vector>
#include <list>

using namespace std;

using Medicamento = string;
using Keyword = string;
using Caducidad = string;

class GestorMedicamentos {
private:

public:
    // Complejidad:
    GestorMedicamentos() {

    };

    // Complejidad:
    void comprar(Medicamento const& nombre, Caducidad const& fecha, int unids, list<Keyword> const& keywords) {

    }

    // Complejidad:
    list<pair<int, Caducidad>> existencias(Medicamento const& nombre) {

    }

    // Complejidad:
    void consumir(Medicamento const& nombre) {

    }

    // Complejidad:
    list<Medicamento> buscar(Keyword const& keyword) {

    }

    // Complejidad:
    void quitarCaducados(Caducidad const& fecha) {

    }
};


bool resuelveCaso() {
    string comando;
    Medicamento nombre; Caducidad fecha; Keyword keyword;
    cin >> comando;
    if (!cin) return false;

    GestorMedicamentos gestor;
    while (comando != "FIN") {
        try {
            if (comando == "comprar") {
                int unids; string linea;
                cin >> nombre >> fecha >> unids;
                cin.get(); // Para consumir el espacio
                list<Keyword> keywords;
                getline(cin, linea);
                stringstream ss(linea);
                while (ss >> keyword) {
                    if (keyword.back() == '\r') keyword.pop_back();
                    keywords.push_back(keyword);
                }
                gestor.comprar(nombre, fecha, unids, keywords);
            }
            else if (comando == "existencias") {
                cin >> nombre;
                auto existencias = gestor.existencias(nombre);
                if (existencias.empty()) cout << "No hay existencias de " << nombre << endl;
                else {
                    cout << "Existencias de " << nombre << ":\n";
                    for (auto const& [unids, f] : existencias)
                        cout << "\t" << unids << " unidades caducan el " << f << endl;
                }
            }
            else if (comando == "consumir") {
                cin >> nombre;
                gestor.consumir(nombre);
            }
            else if (comando == "buscar") {
                cin >> keyword;
                cout << "Medicamentos relacionados con " << keyword << ":";
                for (Medicamento const& m : gestor.buscar(keyword))
                    cout << " " << m;
                cout << endl;
            }
            else if (comando == "quitarCaducados") {
                cin >> fecha;
                gestor.quitarCaducados(fecha);
            }
        }
        catch (std::exception& e) { // Está por genericidad, pero el TAD no debería lanzar ninguna excepción
            cout << "ERROR: " << e.what() << "\n";
        }
        cin >> comando;
    }

    cout << "---\n";
    return true;
}


//#define DOMJUDGE
int main() {
#ifndef DOMJUDGE
    ifstream in("input3.txt");
    auto cinbuf = std::cin.rdbuf(in.rdbuf()); //save old buf and redirect std::cin to casos.txt
#endif

    while (resuelveCaso()) {}

#ifndef DOMJUDGE // para dejar todo como estaba al principio
    std::cin.rdbuf(cinbuf);
#endif
    return 0;
}
