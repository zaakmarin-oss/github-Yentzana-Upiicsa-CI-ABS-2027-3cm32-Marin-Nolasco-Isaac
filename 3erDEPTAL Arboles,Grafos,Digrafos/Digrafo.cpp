
#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <climits>
#include <algorithm>

using namespace std;

struct Conexion {
    string desde;
    string hasta;
    string identificador;
    int costo;
};

class RedDirigida {

private:

    vector<string> vertices;
    vector<Conexion> conexiones;

    bool existeVertice(string nombre) {

        int i;

        for (i = 0; i < (int)vertices.size(); i++) {

            if (vertices[i] == nombre) {
                return true;
            }
        }

        return false;
    }

    void registrarVertice(string nombre) {

        if (!existeVertice(nombre)) {
            vertices.push_back(nombre);
        }
    }

    int buscarVertice(string nombre) {

        int i;

        for (i = 0; i < (int)vertices.size(); i++) {

            if (vertices[i] == nombre) {
                return i;
            }
        }

        return -1;
    }

public:

    void conectar(string origen, string destino,
                  string clave, int costo) {

        registrarVertice(origen);
        registrarVertice(destino);

        Conexion nueva;

        nueva.desde = origen;
        nueva.hasta = destino;
        nueva.identificador = clave;
        nueva.costo = costo;

        conexiones.push_back(nueva);

        cout << "Conexion registrada correctamente.\n";
    }

    void importarDatos() {

        ifstream entrada;
        entrada.open("conexiones.txt");

        if (!entrada.is_open()) {

            cout << "Archivo no encontrado. Creando ejemplo...\n";

            ofstream salida;
            salida.open("conexiones.txt");

            salida << "A B AB 4\n";
            salida << "A C AC 2\n";
            salida << "C B CB 1\n";
            salida << "B D BD 5\n";
            salida << "C D CD 8\n";
            salida << "D E DE 3\n";
            salida << "C E CE 10\n";

            salida.close();

            entrada.open("conexiones.txt");
        }

        string origen, destino, clave;
        int costo;
        int contador = 0;

        while (entrada >> origen >> destino >> clave >> costo) {

            registrarVertice(origen);
            registrarVertice(destino);

            Conexion nueva;

            nueva.desde = origen;
            nueva.hasta = destino;
            nueva.identificador = clave;
            nueva.costo = costo;

            conexiones.push_back(nueva);

            contador++;
        }

        entrada.close();

        cout << "\nSe importaron " << contador;
        cout << " conexiones correctamente.\n";
    }

    void consultarRed() {

        cout << "\n= RED DIRIGIDA =\n";

        if (conexiones.empty()) {

            cout << "No existen conexiones registradas.\n";
            return;
        }

        int i;

        for (i = 0; i < (int)conexiones.size(); i++) {

            cout << "\nConexion #" << i + 1 << endl;

            cout << "Identificador: "
                 << conexiones[i].identificador << endl;

            cout << "Origen: "
                 << conexiones[i].desde << endl;

            cout << "Destino: "
                 << conexiones[i].hasta << endl;

            cout << "Costo: "
                 << conexiones[i].costo << endl;

            cout << "Direccion: "
                 << conexiones[i].desde
                 << " ---> "
                 << conexiones[i].hasta << endl;
        }

        cout << "\nTotal de vertices: " << vertices.size();
        cout << "\nTotal de conexiones: " << conexiones.size();
        cout << endl;
    }

    void calcularRecorrido(string origen, string destino) {

        int inicio = buscarVertice(origen);
        int fin = buscarVertice(destino);

        if (inicio == -1 || fin == -1) {

            cout << "El origen o destino no existe.\n";
            return;
        }

        int cantidad = vertices.size();

        vector<int> distancia(cantidad, INT_MAX);
        vector<int> anterior(cantidad, -1);

        distancia[inicio] = 0;

        int i, j;

        for (i = 0; i < cantidad - 1; i++) {

            bool cambio = false;

            for (j = 0; j < (int)conexiones.size(); j++) {

                int u = buscarVertice(conexiones[j].desde);
                int v = buscarVertice(conexiones[j].hasta);

                if (distancia[u] != INT_MAX) {

                    if (distancia[u] + conexiones[j].costo
                        < distancia[v]) {

                        distancia[v] =
                            distancia[u] + conexiones[j].costo;

                        anterior[v] = u;

                        cambio = true;
                    }
                }
            }

            if (!cambio) {
                break;
            }
        }

        for (j = 0; j < (int)conexiones.size(); j++) {

            int u = buscarVertice(conexiones[j].desde);
            int v = buscarVertice(conexiones[j].hasta);

            if (distancia[u] != INT_MAX &&
                distancia[u] + conexiones[j].costo < distancia[v]) {

                cout << "Existe un ciclo de costo negativo.\n";
                return;
            }
        }

        if (distancia[fin] == INT_MAX) {

            cout << "No existe un recorrido entre ";
            cout << origen << " y " << destino << ".\n";

            return;
        }

        vector<string> camino;

        int actual = fin;

        while (actual != -1) {

            camino.push_back(vertices[actual]);

            if (actual == inicio) {
                break;
            }

            actual = anterior[actual];
        }

        if (camino[camino.size() - 1] != origen) {

            cout << "No fue posible reconstruir el recorrido.\n";
            return;
        }

        reverse(camino.begin(), camino.end());

        cout << "\n= RESULTADO =\n";

        cout << "Recorrido de menor costo: ";

        for (i = 0; i < (int)camino.size(); i++) {

            cout << camino[i];

            if (i < (int)camino.size() - 1) {
                cout << " -> ";
            }
        }

        cout << "\nCosto total: " << distancia[fin] << endl;
    }

    void consultarVertices() {

        cout << "\n= VERTICES =\n";

        if (vertices.empty()) {

            cout << "No hay vertices registrados.\n";
            return;
        }

        int i;

        for (i = 0; i < (int)vertices.size(); i++) {

            cout << i + 1 << ". " << vertices[i] << endl;
        }
    }
};

int main() {

    RedDirigida red;

    int opcion;
    int costo;

    string origen;
    string destino;
    string clave;

    do {

        cout << "\nSISTEMA DE DIGRAFO\n\n";

        cout << "1. Importar datos desde archivo\n";
        cout << "2. Registrar nueva conexion\n";
        cout << "3. Consultar conexiones\n";
        cout << "4. Consultar vertices\n";
        cout << "5. Calcular recorrido de menor costo\n";
        cout << "6. Terminar programa\n";

        cout << "\nSelecciona una opcion: ";
        cin >> opcion;

        switch (opcion) {

            case 1:

                red.importarDatos();

                break;

            case 2:

                cout << "\nNombre del vertice inicial: ";
                cin >> origen;

                cout << "Nombre del vertice final: ";
                cin >> destino;

                cout << "Identificador de conexion: ";
                cin >> clave;

                cout << "Costo de conexion: ";
                cin >> costo;

                if (costo < 0) {
                    cout << "No se permiten costos negativos.\n";
                } else {
                    red.conectar(origen, destino, clave, costo);
                }

                break;

            case 3:

                red.consultarRed();

                break;

            case 4:

                red.consultarVertices();

                break;

            case 5:

                cout << "\nVertice de partida: ";
                cin >> origen;

                cout << "Vertice de llegada: ";
                cin >> destino;

                red.calcularRecorrido(origen, destino);

                break;

            case 6:

                cout << "\nFinalizando sistema...\n";

                break;

            default:

                cout << "\nOpcion incorrecta.\n";

                break;
        }

    } while (opcion != 6);

    return 0;
}

