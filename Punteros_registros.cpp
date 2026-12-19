#include <iostream>
#include <string>

struct Registro {
    std::string nombre;
    int edad;
    float calificacion;
};

int main() {
    Registro registros[5];
    Registro* ptr = registros;

    for (int i = 0; i < 5; i++) {
        std::cout << "Ingrese nombre, edad y calificación a registrar " << i + 1 << ": ";
        std::cin >> (ptr + i)->nombre >> (ptr + i)->edad >> (ptr + i)->calificacion;
    }

    std::cout << "Registros ingresados: ";
    for (int i = 0; i < 5; i++) {
        std::cout << (ptr + i)->nombre << " " << (ptr + i)->edad << " " << (ptr + i)->calificacion << " | ";
    }
    std::cout << std::endl;

    return 0;
}
