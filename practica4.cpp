#include<iostream>
#include<map>
#include<string>
#include<memory>

struct Textura {
    std::string nombre;
    int ancho,alto,bytes;

    Textura(const std::string& n, int w, int h, int b)
     : nombre(n), ancho(w), alto(h), bytes(b) {}

     void info() const {
        std::cout << nombre << "(" << ", Ancho: " << ancho 
                  << ", Alto: " << alto << ")"<< ", Bytes:" << bytes << "\n";}
};

class GestorTexturas {
    private:
        std:: map<std::string, Textura> texturas; // Mapa para almacenar texturas por nombre

    public:
        bool cargarTextura(const std::string& nombre, int ancho, int alto, int bytes) {
            if (texturas.find(nombre) != texturas.end()) {
                std::cout << "La textura '" << nombre << "' ya está cargada.\n";
                return false; // La textura ya existe
            }
            texturas.emplace(std::piecewise_construct,
                std::forward_as_tuple(nombre),
                std::forward_as_tuple(nombre, ancho, alto, bytes));
            
            return true;
        }
    Textura* obtenerTextura(const std::string& nombre) {
            auto it = texturas.find(nombre);
            if (it != texturas.end()) {
                return &(it->second);  // 'second' es el valor del par clave-valor
            }
            return nullptr;
        }

        // Muestra todas las texturas cargadas (iterando con range-based for)
        void listarTexturas() const {
            if (texturas.empty()) {
                std::cout << "No hay texturas cargadas.\n";
                return;
            }
            std::cout << "Texturas en memoria\n";
            for (const auto& par : texturas) {
                par.second.info();  // par.first es la clave, par.second el valor
            }
        }
};

int main() {
    GestorTexturas gestor;

    gestor.cargarTextura("brick_wall", 512, 512, 1048576);
    gestor.cargarTextura("grass_floor", 1024, 1024, 4194304);
    gestor.cargarTextura("skybox", 2048, 1024, 8388608);

    gestor.listarTexturas();

    Textura* tex = gestor.obtenerTextura("grass_floor");
    if (tex) {
        std::cout << "Textura encontrada: ";
        tex->info();
    }

    gestor.cargarTextura("brick_wall", 256, 256, 262144); // ya existe

    return 0;
}
