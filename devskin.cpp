#include <iostream>
using namespace std;

float suma(float);
float resta(float);
float mult(float);
float div(float);

float a, b, r;

int main() {
    int op;
    char opc;

    cout << "Ingresa el primer numero: ";
    cin >> a;

    do {
        cout << "Ingresa la opcion deseada:" << endl;
        cout << "Suma (+)" << endl;
        cout << "Resta (-)" << endl;
        cout << "Multiplicacion (*)" << endl;
        cout << "Division (/)" << endl;
        cin >> opc;

        switch(opc) {
            case '+':
                r = suma(a);
                cout << "El resultado es: " << r << endl;  
                a = r; 
                break;
            case '-':
                r = resta(a);
                cout << "El resultado es: " << r << endl;  
                a = r; 
                break;
            case '*':
                r = mult(a);
                cout << "El resultado es: " << r << endl;  
                a = r; 
                break;
            case '/':
                r = div(a);
                cout << "El resultado es: " << r << endl;  
                a = r; 
                break;
            default: 
                cout << "Ingrese una opcion correcta" << endl;
        }
        cout << "¿Desea hacer otra operacion? (1 = Si, 2 = No): ";
        cin >> op;
    } while (op == 1);

    cout << "Fin del programa" << endl;
    return 0;
}

float suma(float a) {
    cout << endl << "Introduce el siguiente numero: ";
    cin >> b;
    r = a + b;
    return r;  
}

float resta(float a) {
    cout << endl << "Introduce el siguiente numero: ";
    cin >> b;
    r = a - b;
    return r;
}

float mult(float a) {
    cout << endl << "Introduce el siguiente numero: ";
    cin >> b;
    r = a * b;
    return r;
}

float div(float a) {
    cout << endl << "Introduce el siguiente numero: ";
    cin >> b;
    if (b != 0) { 
        r = a / b;
    } else {
        cout << "Error: No se puede dividir por cero" << endl;
        r = a; 
    }
    return r;
}