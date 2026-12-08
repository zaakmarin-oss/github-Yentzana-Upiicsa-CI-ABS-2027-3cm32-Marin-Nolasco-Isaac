#include <iostream>
#include <fstream>
#include <string>

using namespace std;

class Persona {
public:
    string nombre;
    int edad;

    Persona(string n = "", int e = 0) {
        nombre = n;
        edad = e;
    }
};

class Pila {
private:
    Persona datos[10];
    int tope;

public:
    Pila() {
        tope = -1;
    }

    void push(Persona p) {
        if (tope < 9) {
            datos[++tope] = p;
            cout << "\nPersona agregada correctamente.\n";
        } else {
            cout << "\nLa pila esta llena.\n";
        }
    }

    void pop() {
        if (tope >= 0) {
            cout << "\nPersona eliminada: "
                 << datos[tope].nombre << endl;
            tope--;
        } else {
            cout << "\nLa pila esta vacia.\n";
        }
    }

    int tam() {
        return tope + 1;
    }

    Persona get(int i) {
        return datos[i];
    }

    void mostrar() {
        if (tope == -1) {
            cout << "\nNo hay personas registradas.\n";
            return;
        }

        cout << "\n--- PERSONAS REGISTRADAS ---\n";

        for (int i = 0; i <= tope; i++) {
            cout << "\nPersona " << i + 1 << endl;
            cout << "Nombre: " << datos[i].nombre << endl;
            cout << "Edad: " << datos[i].edad << endl;
        }
    }
};

class ArchivoJSON {
public:

    static void escribir(string ruta, Pila& pila) {

        ofstream f(ruta.c_str());

        if (!f) {
            cout << "\nError al crear el archivo.\n";
            return;
        }

        f << "{\n";
        f << "  \"pila\": [\n";

        for (int i = 0; i < pila.tam(); i++) {

            f << "    {\n";
            f << "      \"nombre\": \""
              << pila.get(i).nombre << "\",\n";
            f << "      \"edad\": "
              << pila.get(i).edad << "\n";
            f << "    }";

            if (i < pila.tam() - 1) {
                f << ",";
            }

            f << "\n";
        }

        f << "  ]\n";
        f << "}\n";

        f.close();

        cout << "\nDatos guardados en datos.json correctamente.\n";
    }

    static void leer(string ruta) {

        ifstream f(ruta.c_str());

        if (!f) {
            cout << "\nNo se encontro el archivo JSON.\n";
            return;
        }

        string linea;

        cout << "\n--- CONTENIDO DEL ARCHIVO JSON ---\n\n";

        while (getline(f, linea)) {
            cout << linea << endl;
        }

        f.close();
    }
};

int main() {

    Pila pila;
    int opcion;
    string nombre;
    int edad;

    do {

        cout << "\n= MENU PRINCIPAL =\n";
        cout << "1. Agregar persona\n";
        cout << "2. Eliminar persona\n";
        cout << "3. Mostrar personas\n";
        cout << "4. Cantidad de elementos\n";
        cout << "5. Guardar archivo JSON\n";
        cout << "6. Leer archivo JSON\n";
        cout << "7. Salir\n";

        cout << "Selecciona una opcion: ";
        cin >> opcion;

        switch (opcion) {

            case 1:

                if (pila.tam() == 10) {
                    cout << "\nLa pila esta llena.\n";
                    break;
                }

                cin.ignore(1000, '\n');

                cout << "\nIngresa el nombre: ";
                getline(cin, nombre);

                cout << "Ingresa la edad: ";
                cin >> edad;

                if (edad < 0) {
                    cout << "\nEdad no valida.\n";
                    break;
                }

                pila.push(Persona(nombre, edad));

                break;

            case 2:

                pila.pop();

                break;

            case 3:

                pila.mostrar();

                break;

            case 4:

                cout << "\nCantidad de personas: "
                     << pila.tam() << endl;

                break;

            case 5:

                ArchivoJSON::escribir("datos.json", pila);

                break;

            case 6:

                ArchivoJSON::leer("datos.json");

                break;

            case 7:

                cout << "\nSaliendo del programa...\n";

                break;

            default:

                cout << "\nOpcion no valida. Intenta nuevamente.\n";
        }

    } while (opcion != 7);

    return 0;
}

