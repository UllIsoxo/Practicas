#include <iostream>
using namespace std;

long long factorial(int n) {
    if (n == 0 || n == 1)
        return 1;
    return n * factorial(n - 1);
}

long long fibonacci(int n) {
    if (n == 0) return 0;
    if (n == 1) return 1;
    return fibonacci(n - 1) + fibonacci(n - 2);
}

int main() {
    int opcion, num;
    
    do {
        cout << " Seleccione una opción: ";
        cout << " 1. Calcular Factorial";
        cout << " 2. Calcular Fibonacci";
        cout << " 3. Salir ";
        cin >> opcion;

        switch (opcion) {
            case 1:
                cout << "Ingrese un número: ";
                cin >> num;
                cout << "El factorial de " << num << " es: " << factorial(num) << endl;
                break;
            case 2:
                cout << "Ingrese un número: ";
                cin >> num;
                cout << "El término " << num << " de Fibonacci es: " << fibonacci(num) << endl;
                break;
            case 3:
                cout << "Saliendo del programa...";
                break;
            default:
                cout << "Opción no válida. Intente de nuevo.";
        }
    } while (opcion != 3); 

    return 0;
}
