#include <iostream>
using namespace std;

const int TAM = 4;

int main() {
    int vector4[TAM];

    cout << "Ingrese " << TAM << " valores enteros:" << endl;
    for(int i = 0; i < TAM; i++){
        cin >> vector4[i];
    }

    cout << "\nDirecciones y contenidos del vector:\n";
    for(int i = 0; i < TAM; i++){
        cout << "Direccion de vector4[" << i << "]: " << &vector4[i]
             << " | Contenido: " << vector4[i] << endl;
    }
    return 0;
}
