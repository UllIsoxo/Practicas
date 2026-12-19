#include <iostream>
using namespace std;

int main() {
    char opcion;
    do{
        int var;
        cout << "Ingrese un número entero: ";
        cin >> var;

        int* ptr = &var;

        cout << "Valor de la variable: " << var << endl;
        cout << "Dirección de memoria: " << ptr << endl;
        cout << "Contenido a través del puntero: " << *ptr << endl;
        cout << "Ingresar un valor nuevo (s/n) ";
        cin >> opcion;

    } while (opcion == 's' || opcion == 'S');

    return 0;

}
