#include <iostream>  // Biblioteca estándar para entrada/salida
using namespace std;

// Función que calcula la velocidad y la retorna
double calcularVelocidad(double distancia, double tiempo) {
    return distancia / tiempo;  // Retorna velocidad = distancia / tiempo
}

int main() {
    double distancia, tiempo;

    // Solicita entrada del usuario
    cout << "Ingrese la distancia recorrida (en metros o kilómetros): ";
    cin >> distancia;
    cout << "Ingrese el tiempo empleado (en segundos u horas): ";
    cin >> tiempo;

    // Validación de tiempo para evitar división por cero
    if (tiempo > 0) {
        double velocidad = calcularVelocidad(distancia, tiempo);  // Llamado a la función
        cout << "La velocidad del móvil es: " << velocidad << " unidades por tiempo." << endl;
    } else {
        cout << "El tiempo no puede ser cero o negativo." << endl;
    }

    return 0;  // Indica que el programa terminó correctamente
}
