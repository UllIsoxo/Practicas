#include <iostream>
using namespace std;

#define ARREGLO 6

void imprimir(int A[]) {
    for (int i = 0; i < ARREGLO; i++) {
        cout << A[i] << " ";
    }
    cout << endl;
}

int main() {
    int A[ARREGLO] = {6, 1, 5, 2, 3, 4};
    
    cout << "Datos originales:" << endl;
    imprimir(A);
    
    for (int cont = ARREGLO / 2; cont > 0; cont /= 2) {
        for (int i = cont; i < ARREGLO; i++) {
            int temp = A[i];
            int j = i;
            while (j >= cont && A[j - cont] > temp) {
                A[j] = A[j - cont];
                cout << "Moviendo " << A[j] << " a la posición " << j << ": ";
                imprimir(A);
                j -= cont;
            }
            A[j] = temp;
            cout << "Insertando " << temp << " en la posición " << j << ": ";
            imprimir(A);
        }
        cout << "\nDatos tras gap = " << cont << ":" << endl;
        imprimir(A);
        cout << "------------------------------" << endl;
    }
    
    cout << "\nDatos ordenados:" << endl;
    imprimir(A);
    
    return 0;
}
