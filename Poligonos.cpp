#include <iostream>  // Biblioteca estándar para entrada/salida
#include <cmath>     // Biblioteca para cálculos matemáticos
using namespace std;

// Función para calcular el perímetro de un polígono
float calcularPerimetro(float lado, int numLados) {
    return lado * numLados;  // Retorna perímetro
}

// Función para calcular el área de un polígono
float calcularArea(float perimetro, float apotema) {
    return (perimetro * apotema) / 2;  // Retorna área
}

int main() {
    int opcion;
    float lado, apotema, perimetro, area;
    
    // Menú de selección de polígonos
    cout << "Seleccione el polígono a calcular:" << endl;
    cout << "1. Pentágono" << endl;
    cout << "2. Hexágono" << endl;
    cout << "3. Heptágono" << endl;
    cout << "4. Octágono" << endl;
    cin >> opcion;

    // Pedir entrada de usuario
    cout << "Ingrese la medida de un lado: ";
    cin >> lado;
    cout << "Ingrese la medida del apotema: ";
    cin >> apotema;

    int numLados;
    switch(opcion) {
        case 1: numLados = 5; break;
        case 2: numLados = 6; break;
        case 3: numLados = 7; break;
        case 4: numLados = 8; break;
        default: 
            cout << "Opción inválida." << endl;
            return 1;  // Termina el programa si la opción no es válida
    }

    // Cálculo de perímetro y área
    perimetro = calcularPerimetro(lado, numLados);
    area = calcularArea(perimetro, apotema);

    // Mostrar resultados
    cout << "El perímetro del polígono es: " << perimetro << endl;
    cout << "El área del polígono es: " << area << endl;

    return 0;  // Indica que el programa terminó correctamente
}