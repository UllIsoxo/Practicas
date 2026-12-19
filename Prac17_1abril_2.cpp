#include <iostream>
#include <fstream>
#include <iomanip>  
using namespace std;

struct ganadores {
    int numganador;
    char nombre[10];
    char apellido[10];
    float monedero;
};

int main() {
    ifstream archivo("e:\\archivomone.dat", ios::binary);
    if (!archivo) {
        cout << "Archivo no abierto" << endl;
        return 1;
    }

    cout << left 
         << setw(8) << "Numero" 
         << setw(12) << "Nombre" 
         << setw(12) << "Apellido" 
         << right << setw(10) << "Monedero" << endl;
    cout << "-----------------------------------------" << endl;

    ganadores cliente;
    while (archivo.read(reinterpret_cast<char*>(&cliente), sizeof(ganadores))) {
        if (cliente.numganador != 0) {
            // Formato para cada fila
            cout << left 
                 << setw(8) << cliente.numganador 
                 << setw(12) << cliente.nombre 
                 << setw(12) << cliente.apellido 
                 << right << fixed << setprecision(0)
                 << setw(10) << cliente.monedero 
                 << endl;
        }
    }
    
    archivo.close();
    return 0;
}