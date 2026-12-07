
#include <iostream>
#include <vector>

using namespace std;

struct Nodo {
    int valor;
    Nodo* izquierda;
    Nodo* derecha;
};

class Arbol {
private:
    Nodo* raiz;

    Nodo* crearNodo(int numero) {
        Nodo* nuevo = new Nodo;

        nuevo->valor = numero;
        nuevo->izquierda = NULL;
        nuevo->derecha = NULL;

        return nuevo;
    }

    void recorridoInorden(Nodo* actual) {
        if (actual != NULL) {
            recorridoInorden(actual->izquierda);
            cout << actual->valor << " ";
            recorridoInorden(actual->derecha);
        }
    }

    void recorridoPreorden(Nodo* actual) {
        if (actual != NULL) {
            cout << actual->valor << " ";
            recorridoPreorden(actual->izquierda);
            recorridoPreorden(actual->derecha);
        }
    }

    void recorridoPostorden(Nodo* actual) {
        if (actual != NULL) {
            recorridoPostorden(actual->izquierda);
            recorridoPostorden(actual->derecha);
            cout << actual->valor << " ";
        }
    }

public:
    Arbol() {
        raiz = NULL;
    }

    void insertar(int numero) {
        Nodo* nuevo = crearNodo(numero);

        if (raiz == NULL) {
            raiz = nuevo;
            cout << "Nodo agregado.\n";
            return;
        }

        Nodo* actual = raiz;
        Nodo* padre = NULL;

        while (actual != NULL) {
            padre = actual;

            if (numero < actual->valor) {
                actual = actual->izquierda;
            } else if (numero > actual->valor) {
                actual = actual->derecha;
            } else {
                delete nuevo;
                cout << "El valor ya existe.\n";
                return;
            }
        }

        if (numero < padre->valor) {
            padre->izquierda = nuevo;
        } else {
            padre->derecha = nuevo;
        }

        cout << "Nodo agregado.\n";
    }

    void mostrar() {
        if (raiz == NULL) {
            cout << "El arbol esta vacio.\n";
            return;
        }

        cout << "\nInorden: ";
        recorridoInorden(raiz);

        cout << "\nPreorden: ";
        recorridoPreorden(raiz);

        cout << "\nPostorden: ";
        recorridoPostorden(raiz);

        cout << endl;
    }

    void buscar(int numero) {
        Nodo* actual = raiz;

        while (actual != NULL) {
            if (actual->valor == numero) {
                cout << "El valor " << numero
                     << " si existe en el arbol.\n";
                return;
            }

            if (numero < actual->valor) {
                actual = actual->izquierda;
            } else {
                actual = actual->derecha;
            }
        }

        cout << "El valor " << numero
             << " no existe en el arbol.\n";
    }
};

int main() {
    Arbol arbol;
    int opcion, numero;

    do {
        cout << "\nMENU DE ARBOL BINARIO\n";
        cout << "1. Insertar nodo\n";
        cout << "2. Mostrar recorridos\n";
        cout << "3. Buscar valor\n";
        cout << "4. Salir\n";
        cout << "Selecciona una opcion: ";
        cin >> opcion;

        switch (opcion) {
            case 1:
                cout << "Ingresa un numero: ";
                cin >> numero;
                arbol.insertar(numero);
                break;

            case 2:
                arbol.mostrar();
                break;

            case 3:
                cout << "Numero que deseas buscar: ";
                cin >> numero;
                arbol.buscar(numero);
                break;

            case 4:
                cout << "Finalizando programa...\n";
                break;

            default:
                cout << "Opcion incorrecta.\n";
        }

    } while (opcion != 4);

    return 0;
}

