#include<iostream>
#include<cmath>
#include<vector>

struct Vec3 {       // Estructura para representar un vector en 3D
    float x, y, z;
};

void imprimirVector(const Vec3& v) {   // "const/const auto" sirven para crear variables de solo lectura que el compilador protege contra cambios.
    std::cout << "Vector: (" << v.x << ", " << v.y << ", " << v.z << ")\n";
}

// Función para calcular el producto escalar de dos vectores (ambos const &)
float productoEscalar(const Vec3& a, const Vec3& b) {   
    return a.x * b.x + a.y * a.y + b.z *a.z;
}

//Devuelve un NUEVO vector con la normalización (sin modificar el original)
Vec3 normalizar(const Vec3& v) {
    float mag = std::sqrt(v.x * v.x + v.y * v.y + v.z * v.z);
    if (mag == 0.0f) {
        return {0, 0, 0};   // Evitar división por cero
    }
    return {v.x / mag, v.y / mag, v.z / mag};
}

//Función que calcula la distancia entre dos puntos (usa const & y auto)
auto distancia(const Vec3& a, const Vec3& b) {
    float dx = a.x - b.x;
    float dy = a.y - b.y;
    float dz = a.z - b.z;
    return std::sqrt(dx * dx + dy * dy + dz * dz);
}

// TODO: Implementa esta función según el enunciado
Vec3 puntoMasCercano(const std::vector<Vec3>& nube, const Vec3& consulta) {
    if (nube.empty()) {
        return {0, 0, 0}; // o lanza una excepción
    }
    Vec3 masCercano = nube[0];
    float menorDist = distancia(nube[0], consulta);
    for (const auto& punto : nube) {
        float dist = distancia(punto, consulta);
        if (dist < menorDist) {
            menorDist = dist;
            masCercano = punto;
        }
    }
    return masCercano;
}

int main() {
    Vec3 posicionJugador{3.0f, 4.0f, 0.0f};
    Vec3 posicionEnemigo{1.0f, 2.0f, 3.0f};

    imprimirVector(posicionJugador);
    imprimirVector(posicionEnemigo);

    float dot = productoEscalar(posicionJugador, posicionEnemigo);
    std::cout << "Producto escalar: " << dot << "\n";

    Vec3 dirNormalizada = normalizar(posicionEnemigo);
    std::cout << "Vector normalizado del enemigo" ;
    imprimirVector(dirNormalizada);

    std:: cout << "Distancia entre jugador y enemigo: " << distancia(posicionJugador, posicionEnemigo) << "\n";

    std::vector<Vec3> puntos = {
            {1, 2, 3},
            {4, 5, 6},
            {7, 8, 9},
            {0, 0, 0}
        };
        Vec3 consulta = {3, 3, 3};
        Vec3 encontrado = puntoMasCercano(puntos, consulta);
        std::cout << "El punto más cercano a (" << consulta.x << "," 
                << consulta.y << "," << consulta.z << ") es ("
                << encontrado.x << "," << encontrado.y << "," 
                << encontrado.z << ")\n";

    return 0;
}