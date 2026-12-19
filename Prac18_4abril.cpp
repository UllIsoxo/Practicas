#include <iostream>
#include <fstream>
#include <iomanip>
#include <cctype>
#include <limits> // Necesario para numeric_limits
using namespace std;

struct Ganador {
    int numganador;
    char nombre[10];
    char apellido[10];
    float monedero;
};

void createFile(const string &filename) {
    ofstream file(filename, ios::binary);
    if (!file) {
        cout << "Error al crear el archivo\n";
        return;
    }
    Ganador init = {0, "", "", 0.0f};
    for (int i = 0; i < 10; ++i)
        file.write(reinterpret_cast<const char*>(&init), sizeof(Ganador));
    file.close();
    cout << "\nArchivo creado con 10 registros.\n";
}

void updateRecord(const string &filename) {
    fstream file(filename, ios::in | ios::out | ios::binary);
    if (!file) {
        cout << "Error al abrir el archivo\n";
        return;
    }
    int num;
    while (true) {
        cout << "\nNúmero de registro (1-10, 0 para salir): ";
        if (!(cin >> num)) {
            cout << "Entrada inválida. Por favor, ingrese un número entero.\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            continue;
        }
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        if (num == 0)
            break;
        if (num < 1 || num > 10) {
            cout << "Número inválido. Debe ser entre 1 y 10.\n";
            continue;
        }
        Ganador g;
        g.numganador = num;
        cout << "Nombre (max 9 caracteres): ";
        cin.getline(g.nombre, sizeof(g.nombre));
        cout << "Apellido (max 9 caracteres): ";
        cin.getline(g.apellido, sizeof(g.apellido));
        cout << "Monto del monedero: ";
        while (!(cin >> g.monedero)) {
            cout << "Entrada inválida. Por favor, ingrese un número decimal.\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Monto del monedero: ";
        }
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        file.seekp((num - 1) * sizeof(Ganador), ios::beg);
        file.write(reinterpret_cast<const char*>(&g), sizeof(Ganador));
        if (!file) {
            cout << "Error al escribir en el archivo.\n";
            continue;
        }
        cout << "Registro actualizado!\n";
    }
    file.close();
}

void displayRecords(const string &filename) {
    ifstream file(filename, ios::binary);
    if (!file) {
        cout << "Error al abrir el archivo\n";
        return;
    }
    cout << "\n" << left 
         << setw(8)  << "REGISTRO" 
         << setw(12) << "NOMBRE" 
         << setw(12) << "APELLIDO" 
         << right << setw(15) << "MONEDERO" << "\n"
         << string(47, '=') << "\n";
    Ganador g;
    bool found = false;
    while (file.read(reinterpret_cast<char*>(&g), sizeof(Ganador))) {
        if (g.numganador != 0) {
            cout << left << setw(8)  << g.numganador
                 << setw(12) << g.nombre
                 << setw(12) << g.apellido
                 << right << fixed << setprecision(2)
                 << setw(15) << g.monedero << "\n";
            found = true;
        }
    }
    if (!found)
        cout << "No hay registros activos.\n";
    file.close();
}

void manageWallet(const string &filename) {
    fstream file(filename, ios::in | ios::out | ios::binary);
    if (!file) {
        cout << "Error al abrir el archivo\n";
        return;
    }
    int num;
    cout << "\nNúmero de registro (1-10): ";
    if (!(cin >> num)) {
        cout << "Entrada inválida. Por favor, ingrese un número entero.\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        file.close();
        return;
    }
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    if (num < 1 || num > 10) {
        cout << "Número inválido.\n";
        file.close();
        return;
    }
    file.seekg((num - 1) * sizeof(Ganador), ios::beg);
    Ganador g;
    file.read(reinterpret_cast<char*>(&g), sizeof(Ganador));
    if (!file) {
        cout << "Error al leer el registro.\n";
        file.close();
        return;
    }
    if (g.numganador == 0) {
        cout << "Registro no asignado.\n";
        file.close();
        return;
    }
    cout << "\nRegistro #" << num
         << "\nTitular: " << g.nombre << " " << g.apellido
         << "\nSaldo actual: $" << fixed << setprecision(2) << g.monedero << "\n";
    char op;
    cout << "Operación (D para depósito, R para retiro): ";
    cin >> op;
    op = toupper(op);
    while (op != 'D' && op != 'R') {
        cout << "Operación inválida. Por favor, ingrese D o R.\n";
        cin >> op;
        op = toupper(op);
    }
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    float monto;
    cout << "Monto: ";
    while (!(cin >> monto) || monto < 0) {
        if (cin.fail()) {
            cout << "Entrada inválida. Por favor, ingrese un número decimal.\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        } else {
            cout << "El monto no puede ser negativo.\n";
        }
        cout << "Monto: ";
    }
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    if (op == 'D')
        g.monedero += monto;
    else if (op == 'R') {
        if (monto > g.monedero) {
            cout << "Fondos insuficientes!\n";
            file.close();
            return;
        }
        g.monedero -= monto;
    }
    file.seekp((num - 1) * sizeof(Ganador), ios::beg);
    file.write(reinterpret_cast<const char*>(&g), sizeof(Ganador));
    if (!file) {
        cout << "Error al escribir en el archivo.\n";
        file.close();
        return;
    }
    cout << "Nuevo saldo: $" << g.monedero << "\n";
    file.close();
}

int main() {
    const string filename = "datos.dat";
    int opcion;
    do {
        cout << "\n=== ADMINISTRADOR ===\n"
             << "1. Crear archivo nuevo\n"
             << "2. Editar registros\n"
             << "3. Mostrar registros\n"
             << "4. Operar monedero\n"
             << "5. Salir\n"
             << "Seleccione: ";
        cin >> opcion;
        switch (opcion) {
            case 1:
                createFile(filename);
                break;
            case 2:
                updateRecord(filename);
                break;
            case 3:
                displayRecords(filename);
                break;
            case 4:
                manageWallet(filename);
                break;
            case 5:
                cout << "Saliendo...\n";
                break;
            default:
                cout << "Opción inválida.\n";
                break;
        }
    } while (opcion != 5);
    return 0;
}