#include <iostream>  // Bibliotecas necesarias
#include <cmath>     
#include <map>

using namespace std; // Evita escribir std:: antes de cada instrucción

// Definir la estructura Retiro
struct Retiro {       
    float TIR = 3.82; // Flotante para manejar decimales
    int salario;      // Entero para almacenar el salario
    int antiguedad;   // Entero para almacenar los años trabajados
};

// Funciones para mostrar las opciones de retiro
void opcion1() {
    cout << "Plan Personal de Retiro (PPR)" << endl;
}

void opcion2() {
    cout << "Pensión Gubernamental" << endl;
}

// Función para validar si la antigüedad permite acceder a la pensión
bool validarAntiguedad(int antiguedad) { 
    return antiguedad >= 8;
}

// Función para calcular el monto de retiro
double calcularRetiro(double salario, int antiguedad) { 
    return salario * (0.1 * antiguedad);  // Ejemplo: Retiro basado en 10% del salario por cada año
}

int main() {
    Retiro usuario;  // Crear una variable de tipo Retiro
    int opcion;

    // Solicitar datos del usuario
    cout << "Ingrese su salario mensual: ";
    cin >> usuario.salario;
    cout << "Ingrese sus años de antigüedad: ";
    cin >> usuario.antiguedad;

    cout << "\nSeleccione una forma de ahorro para el retiro:" << endl;
    cout << "1. Plan Personal de Retiro (PPR)" << endl;
    cout << "2. Pensión Gubernamental" << endl;
    cin >> opcion;

    switch(opcion) {
        case 1:
            opcion1();
            cout << "Monto estimado de retiro: $" << calcularRetiro(usuario.salario, usuario.antiguedad) << endl;
            break;
        case 2:
            opcion2();
            if (validarAntiguedad(usuario.antiguedad)) {
                cout << "Usted es elegible para la pensión." << endl;
                cout << "Monto estimado de retiro: $" << calcularRetiro(usuario.salario, usuario.antiguedad) << endl;
            } else {
                cout << "No cumple con los requisitos de antigüedad para la pensión gubernamental." << endl;
            }
            break;
        default:
            cout << "Opción inválida." << endl;
    }

    return 0;
}
