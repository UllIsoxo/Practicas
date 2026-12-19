#include <iostream>
using namespace std;

#define ARREGLO 10

int main() {
    int a[ARREGLO] = {50, 6, 2, 8, 10, 12, 89, 68, 45, 37};
    int intercambio;

    cout << "Datos originales:\n";
    for (int i = 0; i < ARREGLO; i++) {
        cout << a[i] << " ";
    }
    cout << "\n\n";

    // Algoritmo de burbuja
    for (int pass = 0; pass < ARREGLO - 1; pass++) {
        bool huboIntercambio = false;               //el bool hace que marque la impresion en consola si es que detecta cambios en la posicion de los datos dentro de la memoria
        cout << "--- Paso " << pass + 1 << " ---\n";
        
        for (int i = 0; i < ARREGLO - 1 - pass; i++) {
            if (a[i] > a[i + 1]) {
                // Intercambio
                intercambio = a[i];
                a[i] = a[i + 1];
                a[i + 1] = intercambio;
                huboIntercambio = true;

                // Mostrar el arreglo después del intercambio de posicion de datos
                cout << "Intercambio " << a[i] << " <-> " << a[i + 1] << ": ";
                for (int j = 0; j < ARREGLO; j++) {
                    cout << a[j] << " ";
                }
                cout << endl;
            }
        }

        if (!huboIntercambio) break; // Optimización, cuando ya no detecte cambios va a dejar de imprimir y ejecutarse el ciclo.
    }

    cout << "\nDatos ordenados:\n";
    for (int i = 0; i < ARREGLO; i++) {
        cout << a[i] << " ";
    }

    return 0;
}