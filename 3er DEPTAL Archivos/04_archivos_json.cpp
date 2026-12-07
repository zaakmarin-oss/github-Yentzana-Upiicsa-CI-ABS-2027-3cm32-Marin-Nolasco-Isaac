#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <sstream>
#include <regex>
#include <iomanip>

using namespace std;

// Objeto: cada alumno agrupa varios datos.
struct Alumno {
    int matricula;
    string nombre;
    int edad;
    double promedio;
};

// ADT (Tipo Abstracto de Datos): Lista.
// Se utiliza la misma lista en los cuatro formatos.
class Lista {
private:
    vector<Alumno> elementos;

public:
    void insertar(Alumno alumno) {
        elementos.push_back(alumno);
    }

    int tamanio() const {
        return static_cast<int>(elementos.size());
    }

    void mostrar() const {
        cout << "\n--- Alumnos leidos del archivo ---\n";
        for (const Alumno& a : elementos) {
            cout << "Matricula: " << a.matricula
                 << " | Nombre: " << a.nombre
                 << " | Edad: " << a.edad
                 << " | Promedio: " << fixed << setprecision(2)
                 << a.promedio << '\n';
        }
    }
};

bool escribirArchivo(const string& nombre, const Alumno datos[], int total) {
    ofstream archivo(nombre);
    if (!archivo.is_open()) return false;

    archivo << "{\n  \"alumnos\": [\n";
    for (int i = 0; i < total; i++) {
        archivo << "    {\n"
                << "      \"matricula\": " << datos[i].matricula << ",\n"
                << "      \"nombre\": \"" << datos[i].nombre << "\",\n"
                << "      \"edad\": " << datos[i].edad << ",\n"
                << "      \"promedio\": " << fixed << setprecision(2)
                << datos[i].promedio << "\n"
                << "    }";
        if (i < total - 1) archivo << ",";
        archivo << "\n";
    }
    archivo << "  ]\n}\n";
    archivo.close();
    return true;
}

string obtenerCampo(const string& bloque, const string& campo) {
    // Busca un campo sencillo dentro de cada objeto JSON.
    regex patron("\"" + campo + "\"\\s*:\\s*(\"([^\"]*)\"|[-+]?[0-9]*\\.?[0-9]+)");
    smatch coincidencia;
    if (regex_search(bloque, coincidencia, patron)) {
        if (coincidencia[2].matched) return coincidencia[2];
        return coincidencia[1];
    }
    return "";
}

bool leerArchivo(const string& nombre, Lista& lista) {
    ifstream archivo(nombre);
    if (!archivo.is_open()) return false;

    stringstream buffer;
    buffer << archivo.rdbuf();
    string contenido = buffer.str();
    archivo.close();

    // Este ejemplo lee objetos JSON simples, como los que genera el programa.
    regex patronObjeto("\\{[^{}]*\\}");
    auto inicio = sregex_iterator(contenido.begin(), contenido.end(), patronObjeto);
    auto fin = sregex_iterator();

    for (auto it = inicio; it != fin; ++it) {
        string bloque = (*it)[0];
        string matricula = obtenerCampo(bloque, "matricula");
        string nombreAlumno = obtenerCampo(bloque, "nombre");
        string edad = obtenerCampo(bloque, "edad");
        string promedio = obtenerCampo(bloque, "promedio");

        if (!matricula.empty() && !nombreAlumno.empty() &&
            !edad.empty() && !promedio.empty()) {
            Alumno a;
            a.matricula = stoi(matricula);
            a.nombre = nombreAlumno;
            a.edad = stoi(edad);
            a.promedio = stod(promedio);
            lista.insertar(a);
        }
    }
    return true;
}

int main() {
    // Variables individuales.
    string nombreArchivo = "alumnos.json";
    int totalAlumnos = 3;

    // Arreglo de objetos.
    Alumno alumnos[3] = {
        {2026001, "Ana Lopez", 20, 9.20},
        {2026002, "Carlos Ruiz", 21, 8.70},
        {2026003, "Maria Perez", 19, 9.50}
    };

    // Se escribe el arreglo en el archivo.
    if (!escribirArchivo(nombreArchivo, alumnos, totalAlumnos)) {
        cerr << "No se pudo escribir el archivo.\n";
        return 1;
    }

    cout << "Archivo " << nombreArchivo << " creado correctamente.\n";

    // Se lee el archivo y los datos se guardan en el ADT Lista.
    Lista listaAlumnos;
    if (!leerArchivo(nombreArchivo, listaAlumnos)) {
        cerr << "No se pudo leer el archivo.\n";
        return 1;
    }

    listaAlumnos.mostrar();
    cout << "\nTotal de registros en la lista: "
         << listaAlumnos.tamanio() << '\n';

    return 0;
}
