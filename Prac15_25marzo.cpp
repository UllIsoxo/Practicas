#include <iostream>
#include <fstream>
#include <string>
#include <cstdlib>

using namespace std;

int main() {
    const string archivo = "documento.txt";
    char opcion;
    string contenido;

    ofstream archivoSalida(archivo);
    if (!archivoSalida) {
        cerr << "Error al crear el archivo!\n";
        return 1;
    }
    archivoSalida.close();

    do {
        cout << "\n--- Editor de Archivos ---\n";
        cout << "1. Agregar texto\n";
        cout << "2. Finalizar y ver resultado\n";
        cout << "Eleccion: ";
        cin >> opcion;
        cin.ignore();  
        if (opcion == '1') {
            cout << "Escribe tu texto (presiona Enter al finalizar):\n";
            getline(cin, contenido);

            ofstream escritura(archivo, ios::app);
            if (!escritura) {
                cerr << "Error al abrir el archivo!\n";
                return 1;
            }
            escritura << contenido << "\n";
            escritura.close();
        }

    } while (opcion != '2');

    ifstream lectura(archivo);
    cout << "\n--- Contenido Final del Archivo ---\n";
    while (getline(lectura, contenido)) {
        cout << contenido << "\n";
    }
    lectura.close();

    system(("notepad " + archivo).c_str());

    return 0;
}