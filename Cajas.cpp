#include <iostream>
using namespace std;

int registrarVenta(int caja) {
    int venta;
    cout << "Ingresa la cantidad de venta: ";
    cin >> venta;
    return caja + venta;
}

int main() {
    int c1 = 0, c2 = 0, c3 = 0, cajas;
    char continuar = 's';  

    while (continuar == 's' || continuar == 'S') {
        cout << "\n1.Caja 1  2.Caja 2  3.Caja 3  4.Total  5.Salir\nOpción: ";
        cin >> cajas;

        switch (cajas) {
            case 1: c1 = registrarVenta(c1); break;
            case 2: c2 = registrarVenta(c2); break;
            case 3: c3 = registrarVenta(c3); break;
            case 4: cout << "Total de ventas: " << c1 + c2 + c3 << endl; break;
            case 5: cout << "Saliendo del programa...\n"; return 0;
            default: cout << "Opción no válida.\n";
        }

        cout << "¿Registrar otra venta? (s/n): ";
        cin >> continuar;
    }
return 0;
}