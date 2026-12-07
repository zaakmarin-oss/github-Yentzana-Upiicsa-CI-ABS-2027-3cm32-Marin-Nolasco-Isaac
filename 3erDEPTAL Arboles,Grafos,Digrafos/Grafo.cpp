
#include <iostream>
#include <vector>
#include <string>
#include <climits>

using namespace std;

struct Enlace {
    int destino;
    int distancia;
};

class Grafo {
private:
    vector<string> nombres;
    vector<vector<Enlace> > conexiones;

    int buscar(string nombre) {
        int i;

        for (i = 0; i < (int)nombres.size(); i++) {
            if (nombres[i] == nombre) {
                return i;
            }
        }

        return -1;
    }

    int registrar(string nombre) {
        int posicion = buscar(nombre);

        if (posicion == -1) {
            nombres.push_back(nombre);
            conexiones.push_back(vector<Enlace>());
            posicion = (int)nombres.size() - 1;
        }

        return posicion;
    }

public:
    void agregarConexion(string a, string b, int distancia) {
        int origen = registrar(a);
        int destino = registrar(b);

        Enlace nueva;

        nueva.destino = destino;
        nueva.distancia = distancia;
        conexiones[origen].push_back(nueva);

        nueva.destino = origen;
        conexiones[destino].push_back(nueva);

        cout << "Conexion agregada correctamente.\n";
    }

    void mostrar() {
        int i, j;

        if (nombres.empty()) {
            cout << "El grafo esta vacio.\n";
            return;
        }

        cout << "\nGrafo registrado\n";

        for (i = 0; i < (int)nombres.size(); i++) {
            cout << nombres[i] << ": ";

            for (j = 0; j < (int)conexiones[i].size(); j++) {
                int destino = conexiones[i][j].destino;

                cout << nombres[destino] << " ("
                     << conexiones[i][j].distancia << ") ";

            }

            cout << endl;
        }

        cout << "\nNodos registrados: " << nombres.size() << endl;
    }

    void rutaCorta(string inicio, string fin) {
        int origen = buscar(inicio);
        int destino = buscar(fin);

        if (origen == -1 || destino == -1) {
            cout << "No se encontraron los nodos indicados.\n";
            return;
        }

        int n = (int)nombres.size();

        vector<int> distancia(n, INT_MAX);
        vector<int> anterior(n, -1);
        vector<bool> visitado(n, false);

        distancia[origen] = 0;

        int i, j;

        for (i = 0; i < n; i++) {
            int actual = -1;
            int menor = INT_MAX;

            for (j = 0; j < n; j++) {
                if (!visitado[j] && distancia[j] < menor) {
                    menor = distancia[j];
                    actual = j;
                }
            }

            if (actual == -1) {
                break;
            }

            visitado[actual] = true;

            for (j = 0; j < (int)conexiones[actual].size(); j++) {
                int siguiente = conexiones[actual][j].destino;
                int costo = conexiones[actual][j].distancia;

                if (!visitado[siguiente] &&
                    distancia[actual] + costo < distancia[siguiente]) {

                    distancia[siguiente] = distancia[actual] + costo;
                    anterior[siguiente] = actual;
                }
            }
        }

        if (distancia[destino] == INT_MAX) {
            cout << "No existe una ruta entre esos nodos.\n";
            return;
        }

        vector<int> camino;
        int actual = destino;

        while (actual != -1) {
            camino.push_back(actual);

            if (actual == origen) {
                break;
            }

            actual = anterior[actual];
        }

        if (camino[camino.size() - 1] != origen) {
            cout << "No se pudo obtener la ruta.\n";
            return;
        }

        cout << "\nRuta mas corta: ";

        for (i = (int)camino.size() - 1; i >= 0; i--) {
            cout << nombres[camino[i]];

            if (i > 0) {
                cout << " -> ";
            }
        }

        cout << "\nDistancia total: " << distancia[destino] << endl;
    }
};

int main() {
    Grafo red;

    int opcion, distancia;
    string a, b;

    do {
        cout << "\nMENU DE GRAFO\n";
        cout << "1. Agregar conexion\n";
        cout << "2. Mostrar grafo\n";
        cout << "3. Buscar ruta mas corta\n";
        cout << "4. Salir\n";
        cout << "Selecciona una opcion: ";
        cin >> opcion;

        switch (opcion) {
            case 1:
                cout << "Primer nodo: ";
                cin >> a;

                cout << "Segundo nodo: ";
                cin >> b;

                cout << "Distancia: ";
                cin >> distancia;

                if (distancia < 0) {
                    cout << "La distancia no puede ser negativa.\n";
                } else {
                    red.agregarConexion(a, b, distancia);
                }
                break;

            case 2:
                red.mostrar();
                break;

            case 3:
                cout << "Nodo de inicio: ";
                cin >> a;

                cout << "Nodo de destino: ";
                cin >> b;

                red.rutaCorta(a, b);
                break;

            case 4:
                cout << "Cerrando programa...\n";
                break;

            default:
                cout << "Opcion no valida.\n";
        }

    } while (opcion != 4);

    return 0;
}

