//Nombre: Oscar Silva Urbina
//Coste Total O(n): 
//En su mayoria las operaciones tienen un coste O(1), por la combinacion de acceso por clave en los 'HashMap' y las
// operaciones de coste constante de la 'List'. Se observa el O(n) en el metodo recent(N), siendo N el Numero solicitado de canciones,
// debido al recorrido de la lista historial.
// Casos como en los de play() o erase() que podrian haber sido lineales, por hacer un recorrido ya sea en la lista playlist o historial
//para ver donde esta el elemento, se consigue de forma constante por el acceso al elemento mediante iterador


#include <iostream>
#include <fstream>
#include <string>
#include <cassert>
#include <stdexcept>
#include <list>
//Añadido
#include <unordered_map>
using namespace std;

using cancion = std::string;
using artista = std::string;

using IteradorLista = list<cancion>::iterator;

class iPud {
private:
    struct InfoCancion {
        artista autor;
        int duracion;
        IteradorLista itPlaylist{}; //Iterador  al nodo en playlist
        IteradorLista itHistorial{}; //Iterador al nodo en historial
        bool enPlayList = false;
        bool enHistorial = false;
    };

    unordered_map<cancion, InfoCancion> mapaCanciones;
    list<cancion> playlist;
    list<cancion> historial;
    int tiempoTotalPlaylist;


public:

    iPud() : tiempoTotalPlaylist(0) {}; //Inicializamos el tiempo en 0 

    //Coste O(1)
    void addSong(const cancion& tit, const artista& aut, int dur) {
        if (mapaCanciones.count(tit)) {
            throw invalid_argument("addSong");
        }
        InfoCancion info; 
        info.autor = aut;
        info.duracion = dur;
        mapaCanciones[tit] = info;

    }
    //Coste O(1)
    void addToPlaylist(const cancion& tit) {
        auto it = mapaCanciones.find(tit);
        if (it == mapaCanciones.end()) {
            throw invalid_argument("addToPlaylist");
        }
        //bandera de por si una vez metida una cancion, no la volvamos añadir de nuevo
        if (!it->second.enPlayList) {
            //añadimos cancion al final de la lista
            playlist.push_back(tit);
            it->second.enPlayList = true;
            //iterador al ulitmo elemento añadido
            it->second.itPlaylist = prev(playlist.end()); //asingacion iterador al 'ultimo elemento real'
            tiempoTotalPlaylist += it->second.duracion;

        }
    }
    //Coste O(1)
    cancion current() const {
        if (playlist.empty()) {
            throw invalid_argument("current");
        }
        return playlist.front();
    }

    //Coste O(1)
    //erase con iterador que da pos directa de donde borrar
    void play() {
        if (playlist.empty()) return; 

        cancion song = playlist.front();
        auto& info = mapaCanciones[song];

        //Saco de la playlist
        tiempoTotalPlaylist -= info.duracion; //restamos al tiempo total
        playlist.pop_front();
        info.enPlayList = false;

        //insertar en historial de reproduccion 
        
        //Si ya estaba, borramos la vieja, para 'actualizar'
        if (info.enHistorial) {
            historial.erase(info.itHistorial);
        }
        historial.push_front(song);
        info.enHistorial = true;
        info.itHistorial = historial.begin(); //Asignacion iterador al principio del historial
    }

    //Coste O(1)
    int totalTime() const {
        return tiempoTotalPlaylist;
    }

    //N es el numero solicitado de canciones
    //Coste O(n) por recorrido
    list<cancion> recent(int N) const {
        list<cancion> listaRecientes;
        int cont = 0; 
        for (auto it = historial.begin(); it!= historial.end() && cont < N; ++it){
            listaRecientes.push_back(*it); //Desreferenciar al iterador para acceder a su contenido
            cont++;
        }
        return listaRecientes;
    }

    //Coste O(1) por el uso de iteradores
    void deleteSong(const cancion& tit) {
        auto it = mapaCanciones.find(tit);
        if (it == mapaCanciones.end()) return; // NO se ha encontrado

        //Borrado si en playlist
        if (it->second.enPlayList) {
            tiempoTotalPlaylist -= it->second.duracion;
            playlist.erase(it->second.itPlaylist); //Lo borramos utilizando su iterador
        }

        //Borrado si en historial 
        if (it->second.enHistorial) {
            historial.erase(it->second.itHistorial); //Lo borramos utilizando su iterador
        }

        mapaCanciones.erase(it);
    }
};

bool resuelve() {
    string operacion;
    cin >> operacion;
    if (!cin)
        return false;
    cancion tit; artista aut; int dur;
    iPud ipud;
    while (operacion != "FIN") {
        try {
            if (operacion == "addSong") {
                cin >> tit >> aut >> dur;
                ipud.addSong(tit, aut, dur);
            }
            else if (operacion == "addToPlaylist") {
                cin >> tit;
                ipud.addToPlaylist(tit);
            }
            else if (operacion == "current") {
                tit = ipud.current(); // aunque no se hace nada, puede producir error
            }
            else if (operacion == "play") {
                try {
                    string tocando = ipud.current(); // para saber si la lista es vacía
                    ipud.play();
                    cout << "Sonando " << tocando << '\n';
                }
                catch (invalid_argument e) {
                    cout << "No hay canciones en la lista\n";
                }
            }
            else if (operacion == "totalTime") {
                cout << "Tiempo total " << ipud.totalTime() << '\n';
            }
            else if (operacion == "recent") {
                int N;
                cin >> N;
                auto lista = ipud.recent(N);
                if (lista.empty())
                    cout << "No hay canciones recientes\n";
                else {
                    cout << "Las " << lista.size() << " mas recientes\n";
                    for (auto const& s : lista)
                        cout << "    " << s << '\n';
                }
            }
            else if (operacion == "deleteSong") {
                cin >> tit;
                ipud.deleteSong(tit);
            }
            else { // operacion desconocida
                assert(false);
            }
        }
        catch (invalid_argument e) {
            cout << "ERROR " << e.what() << '\n';
        }
        cin >> operacion;
    }
    cout << "---\n";
    return true;
}

//#define DOMJUDGE
int main() {
#ifndef DOMJUDGE
    ifstream in("input.txt");
    auto cinbuf = std::cin.rdbuf(in.rdbuf()); //save old buf and redirect std::cin to casos.txt
#endif
    while (resuelve());
#ifndef DOMJUDGE // para dejar todo como estaba al principio
    std::cin.rdbuf(cinbuf);
#endif
    return 0;
}
