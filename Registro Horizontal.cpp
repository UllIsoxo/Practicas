#include <iostream>
#include <string>

struct Registro {
    std::string nombre;
    int edad;
    float calificacion;
};

int main() {
    Registro registros[5];

    for (int i = 0; i < 5; i++) {
        std::cout << "Ingrese nombre, edad y calificación " << i + 1 << ": ";
        std::cin >> registros[i].nombre >> registros[i].edad >> registros[i].calificacion;
    }

    std::cout << " Ingresados: ";
    for (int i = 0; i < 5; i++) {
        std::cout << registros[i].nombre << " " << registros[i].edad << " " << registros[i].calificacion << " | ";
    }
    std::cout << std::endl;

    return 0;
}
