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
    fstream archivo("e:\\archivomone.dat", ios::in | ios::out | ios::binary);
    if (!archivo) {
        archivo.open("e:\\archivomone.dat", ios::out | ios::binary);
        archivo.close();
        archivo.open("e:\\archivomone.dat", ios::in | ios::out | ios::binary);
        if (!archivo) {
            cout << "No se pudo crear/abrir el archivo." << endl;
            return 1;
        }
    }

    ganadores clientes;
    cout << "Proporciona el numero o 0 para terminar: ";
    cin >> clientes.numganador;
    while (clientes.numganador != 0) {
        cout << "Proporciona nombre, apellido y monedero: ";
        cin.width(10);
        cin >> clientes.nombre;
        cin.width(10);
        cin >> clientes.apellido;
        cin >> clientes.monedero;
        
        archivo.seekp((clientes.numganador - 1) * sizeof(ganadores));
        archivo.write(reinterpret_cast<char*>(&clientes), sizeof(ganadores));
        
        cout << "Siguiente numero: ";
        cin >> clientes.numganador;
    }
    
    archivo.close();
    return 0;
}

