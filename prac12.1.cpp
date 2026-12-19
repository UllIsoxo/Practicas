#include <iostream>
using namespace std;
#define ARREGLO 10

int main() {
    int x[ARREGLO] = {50, 6, 2, 8, 10, 12, 89, 68, 45, 37};

    cout << "Datos originales:\n";
    for (int i = 0; i < ARREGLO; i++) {
        cout << x[i] << " ";
    }
    cout << "\n\n";

    // Algoritmo de inserción
    for (int i = 1; i < ARREGLO; i++) {
        int index = x[i];
        int a = i - 1;

        cout << "Insertando " << index << " en posición correcta...\n";
        
        while (a >= 0 && x[a] > index) {
            x[a + 1] = x[a]; // Desplazamiento al comparar y determinar si cambiar la pos. de los datos
            a--;

            // Mostrar estado después del desplazamiento de datos
            cout << "Desplazamiento: ";
            for (int j = 0; j < ARREGLO; j++) {
                cout << x[j] << " ";
            }
            cout << endl;
        }

        x[a + 1] = index; // Inserción final de datos

        cout << "Arreglo después de inserción " << i << ": ";
        for (int j = 0; j < ARREGLO; j++) {
            cout << x[j] << " ";
        }
        cout << "\n\n";
    }

    cout << "Datos ordenados:\n";
    for (int i = 0; i < ARREGLO; i++) {
        cout << x[i] << " ";
    }

    return 0;
}