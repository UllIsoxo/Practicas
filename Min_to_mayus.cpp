#include <iostream>
#include <cctype>

void convertirTexto(char* texto) {
    while (*texto) {
        if (islower(*texto)) {
            *texto = toupper(*texto);
        } else if (isupper(*texto)) {
            *texto = tolower(*texto);
        }
        texto++;
    }
}

int main() {
    char texto[100];

    std::cout << "Escribe algo (en minúsculas) ";
    std::cin.getline(texto, 100);

    convertirTexto(texto);

    std::cout << "Converción a mayúsculas: " << texto << std::endl;
    
    return 0;
}
