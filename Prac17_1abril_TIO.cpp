#include <iostream>
#include <fstream>
#include <iomanip>
using namespace std;

struct Ganador {
    int numganador;
    char nombre[10];
    char apellido[10];
    float monedero;
};

void createFile(const string &filename) {
    Ganador g = {0, "", "", 0.0f};
    ofstream archivo(filename, ios::binary);
    if (!archivo) {
        cout << "No se pudo crear el archivo." << endl;
        return;
    }
    for (int i = 0; i < 10; ++i) {
        archivo.write(reinterpret_cast<const char*>(&g), sizeof(Ganador));
    }
    archivo.close();
    cout << "Archivo creado con 10 registros inicializados." << endl;
}

void updateRecord(const string &filename) {
    fstream archivo(filename, ios::in | ios::out | ios::binary);
    if (!archivo) {
        cout << "Archivo no abierto." << endl;
        return;
    }
    Ganador g;
    cout << "Proporciona el número (o 0 para terminar): ";
    cin >> g.numganador;
    while (g.numganador != 0) {
        cout << "Proporciona el nombre, apellido y la cantidad del monedero: ";
        cin >> g.nombre >> g.apellido >> g.monedero;
        archivo.seekp((g.numganador - 1) * sizeof(Ganador), ios::beg);
        archivo.write(reinterpret_cast<const char*>(&g), sizeof(Ganador));
        cout << "Da el siguiente número (o 0 para terminar): ";
        cin >> g.numganador;
    }
    archivo.close();
}

void displayRecords(const string &filename) {
    ifstream archivo(filename, ios::binary);
    if (!archivo) {
        cout << "Archivo no abierto." << endl;
        return;
    }
    cout << setw(8) << "Numero"
         << setw(10) << "Nombre"
         << setw(10) << "Apellido"
         << setw(20) << "Dinero en monedero" << endl;
    Ganador g;
    while (archivo.read(reinterpret_cast<char*>(&g), sizeof(Ganador))) {
        if (g.numganador != 0) {
            cout << setw(3) << g.numganador
                 << setw(10) << g.nombre
                 << setw(11) << g.apellido
                 << setw(12) << fixed << setprecision(2) << g.monedero << endl;
        }
    }
    archivo.close();
}

int main() {
    const string filename = "e:archivomone.dat";
    int opcion;
    do {
        cout << "\nMenú:\n"
             << "1. Crear archivo (10 registros iniciales)\n"
             << "2. Llenar/actualizar registros\n"
             << "3. Consultar registros\n"
             << "4. Salir\n"
             << "Elige una opción: ";
        cin >> opcion;
        switch (opcion) {
            case 1:
                createFile(filename);
                break;
            case 2:
                updateRecord(filename);
                break;
            case 3:
                displayRecords(filename);
                break;
            case 4:
                cout << "Saliendo..." << endl;
                break;
            default:
                cout << "Opción no válida." << endl;
                break;
        }
    } while (opcion != 4);
    return 0;
}
