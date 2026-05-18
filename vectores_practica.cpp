#include <iostream>
#include <vector> 

using namespace std;

class estudiante {
private:
    char* nombre;
    int edad;
    vector<double> notas; // Vector interno para almacenar las notas de este estudiante

public:
    // Constructor (Copia la cadena manualmente a memoria dinámica)
    estudiante(const char* n, int e) {
        nombre = new char[30];
        int i = 0;
        while (n[i] != '\0') {
            nombre[i] = n[i];
            i++;
        }
        nombre[i] = '\0';
        edad = e;
    }

    // Destructor para liberar la memoria del nombre
    ~estudiante() {
        delete[] nombre;
    }

    // Constructor de copia obligatorio para que el vector del main funcione de manera segura
    estudiante(const estudiante& otro) {
        nombre = new char[30];
        int i = 0;
        while (otro.nombre[i] != '\0') {
            nombre[i] = otro.nombre[i];
            i++;
        }
        nombre[i] = '\0';
        edad = otro.edad;
        notas = otro.notas; // Los vectores de C++ se copian automáticamente bien
    }

    // Método para agregar notas al estudiante
    void agregarNota(double nota) {
        if (nota >= 0.0 && nota <= 20.0) { // Rango estándar de notas
            notas.push_back(nota);
        }
    }

    // Método para calcular el promedio de este estudiante específico
    double calcularPromedio() const {
        if (notas.empty()) return 0.0;

        double suma = 0;
        for (size_t i = 0; i < notas.size(); i++) {
            suma += notas[i];
        }
        return suma / notas.size();
    }

    // Métodos de acceso (Getters) necesarios para la lógica del main
    const char* getNombre() const { return nombre; }
    int getEdad() const { return edad; }
};

int main() {
    // 1. Declaramos el vector de estudiantes en el main
    vector<estudiante> listaAlumnos;

    // 2. Creamos los objetos estudiante y les asignamos notas
    estudiante e1("Ana Perez", 18);
    e1.agregarNota(15.5);
    e1.agregarNota(17.0);
    e1.agregarNota(16.2);

    estudiante e2("Juan Lopez", 19);
    e2.agregarNota(11.0);
    e2.agregarNota(14.5);
    e2.agregarNota(13.0);

    estudiante e3("Luis Torres", 20);
    e3.agregarNota(19.0);
    e3.agregarNota(18.5);
    e3.agregarNota(20.0);

    // 3. Insertamos los estudiantes en el vector del main
    listaAlumnos.push_back(e1);
    listaAlumnos.push_back(e2);
    listaAlumnos.push_back(e3);

    // Variables de control para calcular promedios y buscar al mejor estudiante
    double sumaPromediosGenerales = 0.0;
    double mejorPromedio = -1.0; 
    size_t indiceMejorEstudiante = 0;

    cout << "=== PROMEDIOS INDIVIDUALES ===" << endl;
    
    // 4. Recorremos el vector en el main
    for (size_t i = 0; i < listaAlumnos.size(); i++) {
        double promActual = listaAlumnos[i].calcularPromedio();
        
        cout << "Estudiante: " << listaAlumnos[i].getNombre() 
             << " | Promedio: " << promActual << endl;

        // Acumulamos para el promedio general del aula
        sumaPromediosGenerales += promActual;

        // Lógica para encontrar el promedio más alto (mayor nota promedio)
        if (promActual > mejorPromedio) {
            mejorPromedio = promActual;
            indiceMejorEstudiante = i; // Guardamos la posición del mejor
        }
    }

    cout << "==============================" << endl;

    // 5. Cálculos finales e impresiones solicitadas
    if (!listaAlumnos.empty()) {
        double promedioGeneralAula = sumaPromediosGenerales / listaAlumnos.size();
        cout << "\nPromedio general de todos los estudiantes: " << promedioGeneralAula << endl;
        
        cout << "\n=== DATOS DEL ESTUDIANTE CON MAYOR NOTA ===" << endl;
        // Accedemos directamente a la posición guardada usando el índice
        cout << "Nombre: " << listaAlumnos[indiceMejorEstudiante].getNombre() << endl;
        cout << "Edad:   " << listaAlumnos[indiceMejorEstudiante].getEdad() << " anos" << endl;
        cout << "Nota Promedio mas alta: " << mejorPromedio << endl;
        cout << "===========================================" << endl;
    } else {
        cout << "No hay estudiantes registrados en el vector." << endl;
    }

    return 0;
}