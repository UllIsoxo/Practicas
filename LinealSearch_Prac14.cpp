#include <iostream>
#include <iomanip>  
using namespace std;
#define ARREGLO 10

int B_Binaria(int[], int, int, int);
void imprime();
void imprimeMovimiento(int[], int, int, int);

int a[ARREGLO] = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10};
int num_a_buscar, resultado;

int main() {
    cout << "Da un numero entero del 1 al 10:" << endl;
    cin >> num_a_buscar;
    imprime();
    resultado = B_Binaria(a, num_a_buscar, 0, ARREGLO - 1);
    if (resultado != -1)
        cout << "\nEl número está en la posición " << resultado << "\n";
    else
        cout << "\nNúmero no encontrado\n";
    return 0;
}

int B_Binaria(int array[], int buscar, int bajo, int alto) {
    int medio;
    while (bajo <= alto) {
        medio = (bajo + alto) / 2;
        cout << "\nBúsqueda en rango: bajo = " << bajo 
             << ", alto = " << alto 
             << ", mid = " << medio << endl;
        imprimeMovimiento(array, bajo, medio, alto);
        if (buscar == array[medio])
            return medio;
        else if (buscar < array[medio])
            alto = medio - 1;
        else
            bajo = medio + 1;
    }
    return -1;
}

void imprime() {
    cout << "\nÍndices:" << endl;
    for (int i = 0; i < ARREGLO; i++) {
        cout << setw(3) << i << " ";
    }
    cout << "\n----------------------------------------" << endl;
    cout << "Contenidos:" << endl;
    for (int i = 0; i < ARREGLO; i++) {
        cout << setw(3) << a[i] << " ";
    }
    cout << "\n----------------------------------------" << endl;
}

void imprimeMovimiento(int array[], int bajo, int medio, int alto) {
    cout << "Índices:   ";
    for (int i = 0; i < ARREGLO; i++) {
        cout << setw(3) << i << " ";
    }
    cout << "\nValores:   ";
    for (int i = 0; i < ARREGLO; i++) {
        if (i == medio)
            cout << "(" << setw(2) << array[i] << ") ";
        else
            cout << setw(4) << array[i] << " ";
    }
    cout << "\n";
}
