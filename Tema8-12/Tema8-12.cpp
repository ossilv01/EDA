//Oscar Silva Urbina
//EDA63

#include <iostream>
#include <stdexcept>
#include <fstream>
#include <sstream>
#include <vector>
#include <list>
//Añadido
#include <unordered_map>
#include <map>
#include <set>

using namespace std;

using Medicamento = string;
using Keyword = string;
using Caducidad = string;

class GestorMedicamentos {
private:
    //Almacen de medicaments
    //nombre -> [fecha -> unidades]
    unordered_map<Medicamento, map<Caducidad, int>> infoMedicamentos;

    //Buscador palabras clasve
    //PClave-> [medicamento 1, 2, 3...] orden alfabetico
    unordered_map<Keyword, set<Medicamento>> buscadorKeywords;

public:
    // Complejidad: O(1)
    GestorMedicamentos() {};

    //Metricas
    // M = nº medicamentos
    // K = nº keywords
    // C = nº cajas de mismo medicamento
    
    // Complejidad:
    // Coste O (logC + K * logM)
    //  logC por insertar o actualizar la fecha dentro del map interno de infoMedicamentos
    //  Luego el logM * K , porque se recorre las keywords para insertar el nombre en el set ordenado alfabeticamente del buscadorKeyWords
    void comprar(Medicamento const& nombre, Caducidad const& fecha, int unids, list<Keyword> const& keywords) {
        infoMedicamentos[nombre][fecha] += unids; 

        for (Keyword const& kw : keywords) {
            buscadorKeywords[kw].insert(nombre);
        }
    }

    // Complejidad O (C) siendo lineal pues se recorre el map interno
    // para copiar las fechas de caducidad que posee el medicamento
    list<pair<int, Caducidad>> existencias(Medicamento const& nombre) {
        list<pair<int, Caducidad>> listaExistencias;
        auto it = infoMedicamentos.find(nombre);

        if (it != infoMedicamentos.end()) {
            for (auto const& [fecha, unids] : it->second) {
                if (unids > 0) listaExistencias.push_back({ unids, fecha });
            }
        }
        return listaExistencias;
    }

    // Complejidad: O (log C) Pues si se agotan las unidades (== 0) se hace la operacion erase() de un map que tiene dicho coste
    void consumir(Medicamento const& nombre) {
        auto it = infoMedicamentos.find(nombre);
        if (it == infoMedicamentos.end() || it->second.empty()) return;

        auto itCajaMasAntigua = it->second.begin();
        itCajaMasAntigua->second--;

        if (itCajaMasAntigua->second == 0) {
            it->second.erase(itCajaMasAntigua);
        }
    }

    // Complejidad: O (L) donde L es el nº de medicamentos de esa keyword, siendo L < M 
    //Peor caso: O(M)
    // Se busca la palabra clave en buscadorKeywords, O(1) y luego se recorre en busca del medicamento con la palabra clave
    //Si solo hubiese uno, pues se recorreria todo M, pero en el caso de que haya mas (lo mas favorable) pues no recorre todo M
    //sino L 
    list<Medicamento> buscar(Keyword const& keyword) {
        list<Medicamento> resultado;
        auto it = buscadorKeywords.find(keyword);

        if (it != buscadorKeywords.end()) {
            for (Medicamento const& m : it->second) {
                resultado.push_back(m);
            }
        }
        return resultado;
    }

    // Complejidad: O (M * C_Caducadas] ^log C) 
    // Se recorre las M claves de infoMedicamentos 
    // Se borarian las C_Caducadas, donde C_Caducadas < C siempre que no todas las cajas esten caducadas. En tal Caso C_Caducadas = C 
    // Erase de un map con iterador cuesta O(log C)
    //Solo se borran las cajas 'viejas'
    void quitarCaducados(Caducidad const& fecha) {
        for (auto& [nombre, mapaFechas] : infoMedicamentos) {
            auto itFecha = mapaFechas.begin();
            //como estan ordendasd por fechas, borramos las del princpio mientras que sean menores a 'fecha'
            while (itFecha != mapaFechas.end() && itFecha->first < fecha) {
                itFecha = mapaFechas.erase(itFecha); 
            }
        }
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
