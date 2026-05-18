#include <iostream>

using namespace std;

class Matriz {
  private:
    int _data[10][5] = {
      {0, 0, 0, 0, 0},
      {0, 0, 0, 0, 0},
      {0, 0, 0, 0, 0},
      {0, 0, 0, 0, 0},
      {0, 0, 0, 0, 0},
      {0, 0, 0, 0, 0},
      {0, 0, 0, 0, 0},
      {0, 0, 0, 0, 0},
      {0, 0, 0, 0, 0},
      {0, 0, 0, 0, 0},
    };

  public:
    int _longitud_i = 10;
    int _longitud_j = 5;

    void imprimir();
    void dibujar_punto(int i, int j, int valor);
    int obtener_valor(int i, int j);
};


void Matriz::imprimir() {
  for (int i=0; i<_longitud_i; i++) {
    for (int j=0; j<_longitud_j; j++) {
      if (_data[i][j] == 0) {
        cout << " ";
      }
      if (_data[i][j] == 2) {
        cout << "-";
      }
    }    
    cout << endl;
  }
};

void Matriz::dibujar_punto(int i, int j, int valor) {
  _data[i][j] = valor;
};

int Matriz::obtener_valor(int i, int j) {
  return _data[i][j];
};


int main() {
    Matriz Pepe;

    // Algoritmo para imprimir el triangulo

    // Hallando la mitad del eje i
    int mitad_i = Pepe._longitud_i / 2;
    int mitad_j = Pepe._longitud_j / 2;

    int contador = 0;

    // Primera mitad
    while (contador <= mitad_i) {
      for (int x=0; x<=contador; x++) {
        Pepe.dibujar_punto(contador, x, 2);
      }
      contador++;
    }

    // --- Segunda mitad (decreciente) ---
    while (contador < Pepe._longitud_i) {
      // Calculamos cuántos puntos poner según la fila actual
      // Si contador es 3, queremos 2 puntos (x < 2)
      // Si contador es 4, queremos 1 punto  (x < 1)
      int limite_x = Pepe._longitud_i - contador;

      for (int x=0; x < limite_x; x++) {
        Pepe.dibujar_punto(contador, x, 2);
      }
      contador++;
    }

    // ----- Imprimiendo la matriz ------
    Pepe.imprimir();
    return 0;
}