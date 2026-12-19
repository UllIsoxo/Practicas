#include <iostream>
#include <fstream>
#include <iomanip>
using namespace std;


/*usé "struct" al inicio ya que es mas facil de manejar que un "class" ya que
hace el codigo mas compacto por ende más eficiente*/

struct Ganador { 
    int numganador;
    char nombre[10];
    char apellido[10];
    float monedero;
};

class ArchivoMonedero {
    string filename;
public:
    ArchivoMonedero(const string &fname) : filename(fname) {}

    // Crea el archivo con 10 registros inicializados
    void createFile() {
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

    // Actualiza o llena los registros del archivo
    void updateRecord() {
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
            // Ubica el puntero en el registro correspondiente
            archivo.seekp((g.numganador - 1) * sizeof(Ganador), ios::beg);
            archivo.write(reinterpret_cast<const char*>(&g), sizeof(Ganador));
            cout << "Da el siguiente número (o 0 para terminar): ";
            cin >> g.numganador;
        }
        archivo.close();
    }

    // Muestra en pantalla todos los registros (aquellos con número distinto de 0)
    void displayRecords() {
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
            if (g.numganador != 0)
                cout << setw(3) << g.numganador 
                     << setw(10) << g.nombre 
                     << setw(11) << g.apellido 
                     << setw(12) << fixed << setprecision(2) << g.monedero << endl;
        }
        archivo.close();
    }
};

int main() {
    ArchivoMonedero archivo("e:archivomone.dat");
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
                archivo.createFile();
                break;
            case 2:
                archivo.updateRecord();
                break;
            case 3:
                archivo.displayRecords();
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
