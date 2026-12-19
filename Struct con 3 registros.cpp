#include <iostream>
#include <string>

using namespace std;

struct Registro{     //dato/variable compuesta
    int codigo;      //variable entera
    float precio;    //variable flotante
    string nombre;   //variable de cadena de texto
};

//funcion principal
int main(){ 
    Registro datos[3];
    for (int i = 0; i < 3; i++){
        cout << "Registro: " << i+1 << endl;
        cout << "codigo:"; 
        cin >> datos[i].codigo;
        
        cout << "precio ";
        cin >> datos[i].precio;
        
        cin.ignore();
        cout << "Nombre: ";
        getline(cin, datos[i].nombre);
    }
    cout << "Datos:" << endl;
    for (int i = 0; i < 3; i++){
        cout << datos[i].codigo << " | "
             << datos[i].precio << " | "
             << datos[i].nombre << endl;
    }
    
    return 0;
}