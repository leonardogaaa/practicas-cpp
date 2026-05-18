//Ejercicio para concadenar char para volverlo un string sin necesidad de
//la libreria string y ver la direccion de memoria de cada caracter del nombre
#include<iostream>
using namespace std;

class estudiante{
    private:
    char* nombre;
    int edad;
    
    public:

    estudiante(const char* n, int e){
        nombre = new char[30]; 
        int i = 0;
        edad = 0;

        while(n[i] != '\0'){
            nombre[i] = n[i];
            i++;
        }
        nombre[i] = '\0';
        edad = e;
        cout<<"constructor"<<endl;
    }
    
    ~estudiante(){
        delete[] nombre;
    }

    // NUEVO MÉTODO: Concatenar un solo carácter
    void concatenarChar(char c){
        int i = 0;
        
        while(nombre[i] != '\0'){
            i++;
        }
        

        if(i < 29) { 
            nombre[i] = c;      
            nombre[i + 1] = '\0';  
        } else {
            cout << "Error: No hay suficiente espacio en memoria para concatenar mas." << endl;
        }
    }

    void concatenarCadena(const char* otra){
        int i = 0;
        // Buscamos el final de la cadena actual
        while(nombre[i] != '\0'){
            i++;
        }

        int j = 0;
        // Copiamos los caracteres de la otra cadena uno a uno
        while(otra[j] != '\0' && i < 9){
            nombre[i] = otra[j];
            i++;
            j++;
        }
        nombre[i] = '\0'; // Cerramos la cadena
    }

    void mostrar(){
        int i = 0;
        while(nombre[i] != '\0'){
            // Imprime la dirección de memoria de cada carácter y su valor
            cout<<(void*)&nombre[i]<<"-"<<nombre[i]<<endl;
            i++;
        }
        cout<<"nombre: "<<nombre<<endl;
        cout<<"edad: "<<edad<<endl;
    }
};

int main(){
    estudiante estudiante1("sebastiannee",17);
    estudiante1.mostrar();
    estudiante1.concatenarCadena("");
    }