#include <iostream>
#include <iomanip>
using namespace std;

struct Estudiante {
    char nombre[10];
    char apellido[10];
    int edad;
    int semestre;
    float pagos;
};

int main() {
    char opcion;
    do{
        Estudiante est;

        cout << "Ingrese nombre: ";
        cin >> est.nombre;
        cout << "Ingrese apellido: ";
        cin >> est.apellido;
        cout << "Ingrese edad: ";
        cin >> est.edad;
        cout << "Ingrese semestre: ";
        cin >> est.semestre;
        cout << "Ingrese monto de pago (MXN): ";
        cin >> est.pagos;
        
        cout << setw(10) << "Nombre" << setw(12) << "Apellido" << setw(8) << "Edad" 
            << setw(10) << "Semestre" << setw(10) << "Pagos" << endl;
        cout << setw(10) << est.nombre << setw(12) << est.apellido << setw(8) << est.edad 
            << setw(10) << est.semestre << setw(10) << fixed << setprecision(2) << est.pagos << endl;
        
        cout<< "Ingresar otro estudiante (s/n) ";
        cin >> opcion;
    } while (opcion == 's' || opcion == 'S');
    return 0;
}
