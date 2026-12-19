#include <iostream>
#include <string>
#include <limits>
#include <cctype>
using namespace std;

struct Trabajador {
    string nombres;
    string apellidos;
    int antiguedad;
    int edad;
    char genero;
};

struct Nodo {
    Trabajador info;
    Nodo* sig;
    Nodo(const Trabajador& t) : info(t), sig(nullptr) {}
};

Nodo* raiz = nullptr;

void limpiarEntrada() {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

void leerDatos(Trabajador& t) {
    limpiarEntrada();
    cout << "\nIngrese nombres: ";
    getline(cin, t.nombres);

    cout << "Ingrese apellidos: ";
    getline(cin, t.apellidos);

    cout << "Ingrese antigüedad (años): ";
    while (!(cin >> t.antiguedad) || t.antiguedad < 0) {
        cout << "Antigüedad inválida. Intente de nuevo: ";
        limpiarEntrada();
    }

    cout << "Ingrese edad: ";
    while (!(cin >> t.edad) || t.edad < 0) {
        cout << "Edad inválida. Intente de nuevo: ";
        limpiarEntrada();
    }

    do {
        cout << "Ingrese género (F/M): ";
        limpiarEntrada();
        t.genero = toupper(cin.get());
    } while (t.genero != 'F' && t.genero != 'M');
}

void imprimirTrabajador(const Trabajador& t) {
    cout << "Nombres:    " << t.nombres << "\n"
         << "Apellidos:  " << t.apellidos << "\n"
         << "Antigüedad: " << t.antiguedad << " años\n"
         << "Edad:       " << t.edad << "\n"
         << "Género:     " << (t.genero == 'F' ? "Femenino" : "Masculino") << "\n";
}

void agregar() {
    Trabajador t;
    leerDatos(t);
    Nodo* nuevo = new Nodo(t);
    nuevo->sig = raiz;
    raiz = nuevo;
    cout << "¡Trabajador agregado!\n";
}

void imprimir() {
    if (!raiz) {
        cout << "\nNo hay trabajadores ingresados.\n";
        return;
    }
    Nodo* p = raiz;
    int i = 1;
    while (p) {
        cout << "\n---- Trabajador #" << i++ << " ----\n";
        imprimirTrabajador(p->info);
        p = p->sig;
    }
}

void buscarPorNombre() {
    if (!raiz) {
        cout << "\nNo hay trabajadores ingresados.\n";
        return;
    }
    string clave;
    limpiarEntrada();
    cout << "\nIngrese nombre a buscar: ";
    getline(cin, clave);

    Nodo* p = raiz;
    bool hallado = false;
    while (p) {
        if (p->info.nombres.find(clave) != string::npos) {
            cout << "\n-- Coincidencia --\n";
            imprimirTrabajador(p->info);
            hallado = true;
        }
        p = p->sig;
    }
    if (!hallado)
        cout << "No se encontraron coincidencias.\n";
}

void trabajadorMasJoven() {
    if (!raiz) {
        cout << "\nNo hay trabajadores ingresados.\n";
        return;
    }
    Nodo* p = raiz;
    Nodo* joven = raiz;
    while (p) {
        if (p->info.edad < joven->info.edad)
            joven = p;
        p = p->sig;
    }
    cout << "\n--- Trabajador más joven ---\n";
    imprimirTrabajador(joven->info);
}

void trabajadorMayorAntiguedad() {
    if (!raiz) {
        cout << "\nNo hay trabajadores ingresados.\n";
        return;
    }
    Nodo* p = raiz;
    Nodo* viejo = raiz;
    while (p) {
        if (p->info.antiguedad > viejo->info.antiguedad)
            viejo = p;
        p = p->sig;
    }
    cout << "\n--- Trabajador con mayor antigüedad ---\n";
    imprimirTrabajador(viejo->info);
}

void contarMujeres() {
    int cnt = 0;
    Nodo* p = raiz;
    while (p) {
        if (p->info.genero == 'F') cnt++;
        p = p->sig;
    }
    cout << "\nNúmero de trabajadoras (F): " << cnt << "\n";
}

void borrarUltimo() {
    if (!raiz) {
        cout << "\nLa pila está vacía.\n";
        return;
    }
    Nodo* aux = raiz;
    raiz = raiz->sig;
    delete aux;
    cout << "\nÚltimo trabajador eliminado.\n";
}

void menu() {
    cout << "\n=== SISTEMA DE TRABAJADORES (PILA) ===\n"
         << "1. Ingresar datos del trabajador\n"
         << "2. Imprimir todos los trabajadores\n"
         << "3. Buscar por nombre\n"
         << "4. Trabajador más joven\n"
         << "5. Trabajador con mayor antigüedad\n"
         << "6. Número de trabajadoras (F)\n"
         << "7. Borrar último trabajador ingresado\n"
         << "8. Salir\n"
         << "Opción: ";
}

int main() {
    int opcion;
    do {
        menu();
        if (!(cin >> opcion)) {
            limpiarEntrada();
            opcion = 0;
        }
        switch (opcion) {
            case 1: agregar();                  break;
            case 2: imprimir();                 break;
            case 3: buscarPorNombre();          break;
            case 4: trabajadorMasJoven();       break;
            case 5: trabajadorMayorAntiguedad();break;
            case 6: contarMujeres();            break;
            case 7: borrarUltimo();             break;
            case 8: cout << "\nFin del programa.\n"; break;
            default: cout << "\nOpción inválida.\n"; break;
        }
    } while (opcion != 8);

    while (raiz) borrarUltimo();
    return 0;
}