#include <iostream>

using namespace std;

/* Diferencias entre "arreglos" y "struct"
arreglos es una variable con un indice, struct es una variable sin indice, es independiente (para el guardado de informacion en la estructura)*/

struct pokemon{ //no se declara en el main (se declara a nivel pre procesador)
 // variables de la estructura
 char nombre [50];
 char tipo [15];
 float peso;
 char genero;

}pokemon1, pokemon2, pokemon3; //variables de tipo estructura (NO ES UNA VARIABLE ORDINARIA)
int main(){
    cout << "Ingrese nombre del pokemon" << endl;
    cin.getline(pokemon1.nombre, 50, '\n'); // el "cin.getline" se usa para obtener todos los datos de la cadena de texto
    cout << "Ingrese tipo de pokemon" << endl;
    cin.getline(pokemon1.tipo, 15, '\n'); // siempre que se haga referencia a una variable que se encuentra en el "struct x" 
    cout << "Ingrese peso del pokemon" << endl;
    cin >> pokemon1.peso, '\n';
    cout << "Ingrese genero del pokemon" << endl;
    cin >> pokemon1.genero, '\n';

    cout << "\nDatos del Pokemon ingresado:\n";
    cout << "Nombre: " << pokemon1.nombre << endl;
    cout << "Tipo: " << pokemon1.tipo << endl;
    cout << "Peso: " << pokemon1.peso << " kg" << endl;
    cout << "Género: " << pokemon1.genero << endl;
    return 0;
} 
