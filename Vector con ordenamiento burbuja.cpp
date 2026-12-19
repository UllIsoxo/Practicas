#include <iostream>
#include <fstream>
using namespace std;

//algoritmo de ordenamineto: Metodo burbuja
void burbuja(int vec[], int n ) {            // recibe el array y su tamaño 
    for (int i = 0; i < n-1; i++) {         // Primer bucle: Controla todo el algoritmo
        for (int j = 0; j < n-i-1; j++) {   // Segundo bucle: Compara a todos los elementos adyacentes 
            if (vec[j] > vec[j+1]) {        // Condicional que acuta si el segundo actual es es mayor al siguiente
                int t = vec[j];          // Variamble temporal para guardar el valor acutal
                vec[j] = vec[j+1];          // Hace el intercambio de lugar del elemento actual con el siguiente
                vec[j+1] = t;            // Le asigna un valor temporal al siguiente elemento
            }
        }
    }
}


int main() {
    int vector[5];                      // declara un array estatico de 5 espacios 
    
    // Leer datos
    cout << "Ingresa 5 numeros:\n";     // columa de texto
    for (int i = 0; i < 5; i++) {       // Ciclo para capturar el contenido a orddenar
        cin >> vector[i];               // comando que permite capturar contenido
    }
    
    // Imprimir horizontal
    cout << "\nDatos originales: "; // columna de texto
    for (int i = 0; i < 5; i++) {   // ciclo para mostrar el conetenido captutrado
        cout << vector[i] << " ";   // Muestra el contenido capturado
    }
    
    // Ordenar e imprimir
    burbuja(vector, 5);             //llama al metodo burbuja
    cout << "\nOrdenados: ";        //declaracion de texrto
    for (int i = 0; i < 5; i++) {   //ciclo para poder imprimir los valores del vector 
        cout << vector[i] << " ";   //impresion de valores
    }
    
    // declaracion de variables
    int buscar;                         //se declara la variable del algoritmo
    cout << "Valor a buscar:";          //cuadro de texto
    cin >> buscar;                      //captura de datos

    //algoritmo de busqueda lineal
    int pos = -1;                       //Forma correcta de inicializacion [iniciando en posicion no encotrada(-1)]
    for (int i = 0; i < 5; i++) {       //Cilco que indica al algoritmo recorrer el array
        if (vector[i] == buscar){       //Hace la comparacion de cada elemento (empezando desde el primer hasta el ultimo elemento)
            pos = i;                    //Finaliza el programa cuando la variable o el valor buscado sea encontrado
            break;                      //Detiene el algoritmo
        }
    }
    
    if (pos != -1) {
       cout << "encontrado, posicion: " << pos;

    }
    else {
       cout << "No encontrado";
    }
    
    
    return 0;                       // finalizacion del programa
}

  