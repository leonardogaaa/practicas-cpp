#include <iostream>

using namespace std;

class alumno {
private:
    char* nombre;
    float* notas;

public:
    int tam;
    int cant;
    float promedio;

    // Constructor: Inicializa los punteros en nullptr para evitar basura en memoria
    alumno() {
        promedio = 0;
        nombre = nullptr;
        notas = nullptr;
    }

    // Método para solicitar y asignar memoria dinámica a los datos del alumno
    void pedir() {
        cout << "Ingrese el tamano del nombre: " << endl;
        cin >> tam;
        
        // Se añade +1 para reservar el espacio del caracter nulo '\0'
        nombre = new char[tam + 1];
        cin >> nombre;

        cout << "Ingrese la cantidad de notas: " << endl;
        cin >> cant;
        
        notas = new float[cant];
        for (int i = 0; i < cant; i++) {
            cin >> notas[i];
        }
    }

    // Método para mostrar los datos y calcular el promedio dinámicamente
    void mostrar() {
        cout << "\nNombre del alumno: " << nombre << endl;
        cout << "Notas: " << endl;
        
        promedio = 0; // Reinicio para evitar acumulación si se llama más de una vez
        for (int i = 0; i < cant; i++) {
            cout << "Nota [" << i + 1 << "]: " << notas[i] << endl;
            promedio += notas[i];
        }
        
        cout << "El promedio es: " << promedio / cant << endl;
    }

    // Destructor: Libera la memoria del heap asignada a 'nombre' y 'notas'
    ~alumno() {
        delete[] nombre;
        delete[] notas;
        cout << "\nMemoria liberada por el destructor." << endl;
    }
};

int main() {
    // Instanciación dinámica del objeto en el Heap
    alumno* alumno1 = new alumno();
    
    alumno1->pedir();
    alumno1->mostrar();

    // Importante: Al usar 'new' con el objeto, debemos liberar su memoria manualmente
    delete alumno1; 

    return 0;
}