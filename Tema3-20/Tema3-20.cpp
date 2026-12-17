/*
Oscar Silva Urbina
EDA63

Adiciones y datos auxiliares: 

lodoRecogidoArea (vector<int> tamaño m)
Acumula los kilos que han sido limpiados efectivamente en cada área hasta el momento,
para que no contar el exceso de trabajo en un area ya LIMPIA
acotamos gracias a kilosPorArea[area] mediante el uso de min() 

int lodo. 
Suma total de los kilos retirados en  la rama actual

int areasLimpias. 
Numero de areas que han alcanzado su limite de lodo (lodoRecogidoArea[area] == kilosPorArea[area])

int mejorLodo. 
Guarda la mayor cantidad de lodo retirada
Lo inciamos a -1, por si ningun camino es valido (IMPOSIBLE)

mejoresKilosDesde(vector <int> tamañao n). El maximo de kilos que puede 
retirar el voluntario i en su mejor area y, tras acumularlo desde atras, 
almacena en [k+1] la suma optmista de los kilos que puedan retirar voluntarios restantes,
desde k+1 hasta n -1


Coste: 
Se observa un coste de O(n *m) en mejoresKilosDesde pues se calcula los maximos por voluntario
se recorre matriz nxm y uego se recorre linealmente desde atras para acumular las sumas (O(n))
Siendo por lo tanto el coste max de O(n*m) donde n es el numero de voluntarios y m el numero de areas
*/

#include <iostream>
#include <iomanip>
#include <fstream>
#include <vector>
#include <climits>
using namespace std;

template <class T>
ostream& operator<<(ostream& out, vector<T> const& v) {
    for (auto& e : v) out << e << " ";
    return out;
}


// función que resuelve el problema
void resolver(vector<int>& soluc, int k, int n, int m, int l, 
    vector<int>& kilosPorArea, 
    vector<vector<int>> const& kilosPorVoluntario, 
    int& lodo, int& mejorLodo, int& areasLimpias, 
    vector<int>& lodoRecogidoArea,
    const vector<int>& mejoresKilosDesde) {
       
    //Exploramos todas las posibles areas a asignar
    for (int area = 0; area < m; ++area) {
        soluc[k] = area; //asinacion voluntario k al area actual

        //Cuanto lodo aporta esta area
        //Lodo recodgido antes de añadir al voluntario
        int antes = lodoRecogidoArea[area];
        //Acotamos para no contar mas lodo del que realmente hay
        int despues = min(kilosPorArea[area], antes + kilosPorVoluntario[k][area]);
        //los kilos realmente aportados por el voluntario
        int aportado = despues - antes;
        //Comprueba si voluntario ha hecho que area limpia por primera vez
        bool limpiaAhora = (antes < kilosPorArea[area] && despues == kilosPorArea[area]);

        lodoRecogidoArea[area] = despues;
        lodo += aportado;
        if (limpiaAhora) areasLimpias++;

        //Si ya hemos asignado a todo los volutnarios
        if (k == n - 1) {
            //Asignamos el record si alguno comple el minimo de l areas limpias
            if (areasLimpias >= l && lodo > mejorLodo) {
                mejorLodo = lodo;
            }
        }
        else {
            //voluntarios todavia por asignar
            //Aplicamos poda
            //Bajamos si es que el lodo actual mas el maximo teorico que puedan aportar los que quedan
            //supera a la ya mejor solucion, si no, ni nos molestamos en volver a mirar
            if (lodo + mejoresKilosDesde[k + 1] > mejorLodo) {
                resolver(soluc, k + 1, n, m, l, kilosPorArea, kilosPorVoluntario,
                    lodo, mejorLodo, areasLimpias, lodoRecogidoArea, mejoresKilosDesde);
            }
        }
        if (limpiaAhora) areasLimpias--;
        lodo -= aportado;
        lodoRecogidoArea[area] = antes; 
    }
}


// Resuelve un caso de prueba, leyendo de la entrada la
// configuración, y escribiendo la respuesta
void resuelveCaso() {
    // leer los datos de la entrada
    int n, m, l;
    cin >> n >> m >> l;
    //cantidad de lodo presente por area
    vector<int> kilosPorArea(m);
    for (int i = 0; i < m; ++i) {
        cin >> kilosPorArea[i];
    }
    //kilos que retira voluntario i en area j
    vector<vector<int>> kilosPorVoluntario(n, vector<int>(m));
    for (int i = 0; i < n; ++i)
        for (int j = 0; j < m; ++j)
            cin >> kilosPorVoluntario[i][j];

    // se queda con su valor mas alto (su mejor area) de cada voluntario i
    vector <int> mejoresKilos(n, 0);
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < m; ++j) {
            if (kilosPorVoluntario[i][j] > mejoresKilos[i])
                mejoresKilos[i] = kilosPorVoluntario[i][j];
        }
    }
    // suma acumulada 
    //guarda estimacion optimista maxima de los voluntarios restantes
    for (int i = n - 2; i >= 0; --i) {
        mejoresKilos[i] += mejoresKilos[i + 1];
    }

    vector<int> soluc(n);
    int k = 0;
    int lodo = 0; 
    int mejorLodo = -1; //no hay solución válida
    int areasLimpias = 0; 
    vector<int> lodoRecogidoArea(m, 0);
    
    resolver(soluc, k, n, m, l, kilosPorArea, kilosPorVoluntario,
        lodo, mejorLodo, areasLimpias, lodoRecogidoArea, mejoresKilos);

    if (mejorLodo ==-1) cout << "IMPOSIBLE" << endl;
    else cout << mejorLodo << endl;
}

//#define DOMJUDGE
int main() {
    // Para la entrada por fichero.
    // Comentar para acepta el reto
#ifndef DOMJUDGE
    std::ifstream in("input1.txt");
    auto cinbuf = std::cin.rdbuf(in.rdbuf()); //save old buf and redirect std::cin to casos.txt
#endif
    int numCasos;
    std::cin >> numCasos;
    for (int i = 0; i < numCasos; ++i)
        resuelveCaso();

    // Para restablecer entrada. Comentar para acepta el reto
#ifndef DOMJUDGE // para dejar todo como estaba al principio
    std::cin.rdbuf(cinbuf);
    //system("PAUSE");
#endif

    return 0;
}
