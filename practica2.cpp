#include <iostream>
#include <vector>

    int main() {
    std::vector<double> numeros;                               // el "<double>" indica que el vector almacenará valores de tipo double
    double entrada;

        std::cout << "Ingrese números (-1 para terminar):\n" << std::endl;
        while (std::cin >> entrada && entrada != -1) {        // el ciclo tiene una construccion directa"(std::cin >> entrada && entrada != -1)", donde "cin" es valor de entrada y "entrada && entrada != -1" es la condicion 
            numeros.push_back(entrada);
        }
        
        if (numeros.empty()) {                                // la funcion "empty()" verifica si el vector está vacío, es decir, si no se ingresaron números antes de ingresar -1
            std::cout << "No se ingresaron números.\n" << std::endl;
            return 0;
        }
        
        double suma = 0;
        for (const auto& num : numeros) {
            suma += num;
        }

        int pares = 0;
        for (const auto& num : numeros) {                   // para cada elemento num en la colección numeros, haz lo que está entre llaves
            if (static_cast<long long>(num) % 2 == 0) {     // Convertimos a long long para evitar problemas con números decimales usando "static_cast<long long>(num)"
                pares++;
            }
        }
        std::cout << "promedio: " << suma / numeros.size() << "\n" ;
        std::cout << "Números pares: " << pares << "\n" ;

        return 0;
    }