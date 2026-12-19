#include <iostream>  //bibliotecas 
#include <cmath>
#include <map>

using namespace std; //para que jale el programa 

struct Retiro{       //agrupador de datos (bajo el mismo nombre)

    float TIR = 3.14;// flotante que me ayuda a los decimales
    int salario;     // entero para almacenar su salario
    int antiguedad;  // entero para almacenar su antiguedad
   
};

void opcion1() {cout << "Plan personal de retiro (PPR)" << endl; } // no tiene ningun tipo de retorno, son opciones (voids)
void opcion2() {cout << "Pension Gubernamental" << endl;}
bool validacion (int antiguedad){ return antiguedad >= 8; } //bool para comprobar que cumple los requisitos
double calcularRetiro (double salario, double antiguedad, float TIR){ return salario * (TIR * antiguedad); //variable que permite trabajar con numeros mas exactos (en el caso del TIR es decimal)
}

int main() {
    Retiro usuario; //crea una variable tipo "x" en este caso seria tipo "retiro".
    int opcion;
    
    //solicita variables ya sean "x"..."n", en este caso el dato de "salario" y "antiguedad"
    cout << "ingrese su salario mensual: "<< endl;
    cin >> usuario.salario;
    cout << "ingresar antiguedad: " << endl;
    cin >> usuario.antiguedad;

    // solo es una seleccion del tipo opcion (1 y 2)
    cout << "seleccione una forma de ahorro para el retiro: ";
    cin >> opcion;
    cout << "Seleccione su forma de retiro: " << endl;
    cout << "1. Plan personal de retiro (PPR)" << endl;
    cout << "2. Pension Gubernamental" << endl;


    switch(opcion){
        case 1:
             opcion1();
                 cout << "Monto de retiro: $" << calcularRetiro(usuario.salario, usuario.antiguedad,usuario.TIR) << endl; 
                 break;
        case 2:
             opcion2();
                if (validacion(usuario.antiguedad)){
                    cout << "Es seleccionable para la pension" << endl;
                    cout << "Monto de retiro: $" << calcularRetiro(usuario.salario, usuario.antiguedad, usuario.TIR) << endl;
                } else{ 
                    cout << "No seleccionable" << endl;
                }
                break;
            default:
            cout << "Opción inválida." << endl;
        }
    
    return 0;
}