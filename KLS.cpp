#include <iostream>
#include <cmath>

using namespace std;

void suma(double a, double b) { cout << "Suma: " << a + b << endl; }
void resta(double a, double b) { cout << "Resta: " << a - b << endl; }
void multiplicacion(double a, double b) { cout << "Multiplicación: " << a * b << endl; }
void redondeo(double a) { cout << "Redondeo: " << round(a) << endl; }
void potencia(double base, double exp) { cout << "Potencia: " << pow(base, exp) << endl; }
void raiz(double a) { 
    if (a >= 0) cout << "Raíz cuadrada: " << sqrt(a) << endl; 
    else cout << "Error: No se puede calcular la raíz de un número negativo.\n"; 
}

int main() {
    int opcion;
    double n1, n2;

    do {
        cout << "\n1.Suma  2.Resta  3.Multiplicación  4.Redondeo  5.Potencia  6.Raíz  7.Salir\nOpción: ";
        cin >> opcion;

        if (opcion >= 1 && opcion <= 3 || opcion == 5) {
            cout << "Ingresa dos números: "; cin >> n1 >> n2;
        } else if (opcion == 4 || opcion == 6) {
            cout << "Ingresa un número: "; cin >> n1;
        }

        switch (opcion) {
            case 1: suma(n1, n2); break;
            case 2: resta(n1, n2); break;
            case 3: multiplicacion(n1, n2); break;
            case 4: redondeo(n1); break;
            case 5: potencia(n1, n2); break;
            case 6: raiz(n1); break;
            case 7: cout << "Saliendo...\n"; break;
            default: cout << "Opción no válida.\n";
        }
    } while (opcion != 7);

    return 0;
}