#include <iostream>
using namespace std;
#define ARREGLO 10

void imprimir(int a[], int tam) {
    for (int i = 0; i < tam; i++) {
        cout << a[i] << " ";
    }
    cout << endl;
}

void quicksort(int a[], int ini, int fin) {
    int inicio = ini, final = fin, pos = ini, aux;
    int band = 1;
    
    while(band == 1) {
        band = 0;
 
        while((a[pos] <= a[final]) && (pos != final)) {
            final--;
        }
        if(pos != final) {

            aux = a[pos];
            a[pos] = a[final];
            a[final] = aux;
            cout << "Intercambiando (1): ";
            imprimir(a, ARREGLO);
            
            pos = final;
            
            while((a[pos] >= a[inicio]) && (pos != inicio)) {
                inicio++;
            }
            if(pos != inicio) {
                band = 1;
                aux = a[pos];
                a[pos] = a[inicio];
                a[inicio] = aux;
                cout << "Intercambiando (2): ";
                imprimir(a, ARREGLO);
                pos = inicio;  
            }
        }
    }
    
    if((pos - 1) > ini) {
        quicksort(a, ini, pos - 1);
    }
    if(fin > (pos + 1)) {
        quicksort(a, pos + 1, fin);
    }
}

int main() {
    int a[ARREGLO] = {50, 6, 2, 8, 10, 12, 89, 68, 45, 37};
    
    cout << "Datos en el orden original:" << endl;
    imprimir(a, ARREGLO);
    
    cout << "\nValores ordenados:" << endl;
    quicksort(a, 0, ARREGLO - 1);
    
    cout << "\nDatos ordenados final:" << endl;
    imprimir(a, ARREGLO);
    
    return 0;
}
