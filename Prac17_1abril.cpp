#include <iostream>
#include <fstream>
using namespace std;

struct ganadores {
    int numganador;
    char nombre[10];
    char apellido[10];
    float monedero;
};

int main() {
    ganadores inicioclientes = {0, "", "", 0.0f};
    ofstream archivo("e:archivomone.dat", ios::binary);

    if (!archivo) {
        cout << "Archivo no abierto" << endl;
    } else {
        for (int i = 0; i < 10; ++i) {
            archivo.write(reinterpret_cast<const char*>(&inicioclientes), sizeof(inicioclientes));
        }
    }
    return 0;
}
