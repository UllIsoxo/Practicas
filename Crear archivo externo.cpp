#include <iostream>
#include <fstream> //biblioteca para crear archivos en C++

using namespace std;

int main (){
    ofstream RPK ("file.txt");          // se crea/abre el archivo (usando ofstream)

    if (RPK.is_open()) {                // condicional sobre el archivo si esta abierto, entonces: "xyz"
       cout << "Archivo creado";        // Cuadro de texto si se cumple el condicional
       RPK.close();                     // cierra el archivo
    }
    else{                               // si el "if" no se ejecuta, "else" se ejecuta
       cout << "Archivo no creado";     // cuando la condicional no es creada
    }
    return 0;                           // fin del programa
}