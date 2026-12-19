#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <cstdlib>

using namespace std;

const string T_FILE = "documento.txt";

// Función para mostrar el menú
void showMenu() {
    cout << "\n--- File editor ---\n";
    cout << "1. Create/restart file \n";
    cout << "2. Add text\n";
    cout << "3. Read current document \n";
    cout << "4. Edit file \n";
    cout << "5. Exit and show result \n";
    cout << "   Current Choice: ";
}

// Función para leer el archivo y cargar líneas en un vector
vector <string> readLines() {
    vector <string> lines;
    ifstream input (T_FILE);
    string line;
    
    while (getline (input, line)) {
        lines.push_back (line);
    }
    input.close();
    
    return lines;
}

// Función para escribir lineas en el archivo
void writeLines (const vector <string> & lines) {
    ofstream exit (T_FILE);
    for (const string & line : lines) {
        exit << line << "\n";
    }
    exit.close();
}

int main() {
    char option;
    vector <string> lines;
    
    do {
        showMenu();
        cin >> option;
        cin.ignore();  // Limpiar buffer
        
        switch(option) {
            case '1': { // Crear/Reiniciar archivo
                ofstream file (T_FILE);
                file.close();
                cout << "File created/restarted.\n";
                break;
            }
            case '2': { // Agregar texto
                string newText;
                cout << "Text to add: ";
                getline (cin, newText);
                
                ofstream file(T_FILE, ios::app);
                file << newText << "\n";
                file.close();
                cout << "Text added!\n";
                break;
            }
            case '3': { // Leer contenido
                lines = readLines();
                cout << "\n--- Current content ---\n";
                for (size_t i = 0; i < lines.size(); ++i) {
                    cout << "Line " << (i + 1) << ": " << lines[i] << "\n";
                }
                break;
            }
            case '4': { // Modificar linea
                lines = readLines();
                int numberLine;
                string newContent;
                
                cout << "Editing line: ";
                cin >> numberLine;
                cin.ignore();
                
                if (numberLine < 1 || numberLine > lines.size()) {
                    cerr << "Invalid line!\n";
                    break;
                }
                
                cout << "New content: ";
                getline (cin, newContent);
                
                lines [numberLine - 1] = newContent;
                writeLines (lines);
                cout << "Edited line!\n";
                break;
            }
            case '5': // Salir
                break;
            default:
                cerr << "Invalid Option!\n";
        }
    } while (option != '5');

    // Mostrar resultado final y abrir archivo
    lines = readLines();
    cout << "\n--- Result: ---\n";
    for (const string& line : lines) {
        cout << line << "\n";
    }
    
    system (("notepad " + T_FILE).c_str());
    return 0;
}