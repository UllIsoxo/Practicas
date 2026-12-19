#include <iostream>
using namespace std;

#define ARREGLO 10

int main(){

    int X[ARREGLO] = {9, 2, 8, 10, 12, 9, 8, 10, 12, 9};

    int minIndex, temp;

    cout << "Datos en el orden original:\n";
    for(int i = 0; i < ARREGLO; i++){
        cout << X[i] << " ";
    }
    cout << "\n\n";

    for(int i = 0; i < ARREGLO - 1; i++){
        minIndex = i;

        for(int j = i + 1; j < ARREGLO; j++){
            if(X[j] < X[minIndex]){
                minIndex = j;
            }
        }

        if(minIndex != i) {
            temp = X[minIndex];
            X[minIndex] = X[i];
            X[i] = temp;

            cout << "Intercambio " << (i + 1) 
                 << " (X[" << i << "] <-> X[" << minIndex << "]): ";
            for(int k = 0; k < ARREGLO; k++){
                cout << X[k] << " ";
            }
            cout << endl;
        }
    }

    cout << "\nDatos ordenados en secuencia:\n";
    for(int i = 0; i < ARREGLO; i++){
        cout << X[i] << " ";
    }
    cout << endl;

    return 0;
}