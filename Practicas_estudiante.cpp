#include <iostream>

using namespace std;

class estudiante {
private:
    char* nombre;
    int edad;

public:
    // Constructor: Asigna memoria dinámica y copia la cadena
    estudiante(const char* n, int e) {
        nombre = new char[30];
        int i = 0;
        edad = 0;

        // Copia carácter por carácter hasta encontrar el nulo
        while (n[i] != '\0') {
            nombre[i] = n[i];
            i++;
        }
        nombre[i] = '\0'; // Asegura el fin de la cadena
        edad = e;
        
        cout << "constructor" << endl;
    }

    // Destructor: Libera la memoria dinámica reservada en el heap
    ~estudiante() {
        delete[] nombre;
        cout << "destructor" << endl;
    }

    // Muestra los datos y las direcciones de memoria de cada carácter
    void mostrar() {
        int i = 0;
        while (nombre[i] != '\0') {
            // Cast a (void*) para forzar la impresión de la dirección de memoria de cada char
            cout << (void*)&nombre[i] << " - " << nombre[i] << endl;
            i++;
        }
        cout << "nombre: " << nombre << endl;
        cout << "edad: " << edad << endl;
    }    
};

int main() {
    estudiante e1("Ana", 18);
    e1.mostrar();
    
    return 0;
}