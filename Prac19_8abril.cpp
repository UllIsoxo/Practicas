#include <iostream>
#include <cctype>  // para toupper
using namespace std;

struct Arbol {
    int dato;
    Arbol* izq;
    Arbol* der;

    Arbol(int val) : dato(val), izq(nullptr), der(nullptr) {}
};

enum { FALSO = 0, VERDADERO };

Arbol* raiz = nullptr;

void inicializar() {
    raiz = nullptr;
}

bool vacio(Arbol* hoja) {
    return hoja == nullptr;
}

bool eshoja(Arbol* hoja) {
    return hoja && !hoja->izq && !hoja->der;
}

Arbol* insertar(Arbol* raiz, Arbol* hoja, int num) {
    if (!hoja) {
        hoja = new Arbol(num);
        if (!raiz) return hoja;
        else if (num < raiz->dato) raiz->izq = hoja;
        else raiz->der = hoja;
        return hoja;
    } else if (num < hoja->dato) {
        insertar(hoja, hoja->izq, num);
    } else {
        insertar(hoja, hoja->der, num);
    }
    return raiz;
}

bool busqueda(Arbol* hoja, int num) {
    while (hoja) {
        if (num == hoja->dato) return VERDADERO;
        hoja = (num < hoja->dato) ? hoja->izq : hoja->der;
    }
    return FALSO;
}

int alturax(Arbol* hoja, int num) {
    int altura = 1;
    while (hoja) {
        if (num == hoja->dato) return altura;
        altura++;
        hoja = (num < hoja->dato) ? hoja->izq : hoja->der;
    }
    return FALSO;
}

void auxaltura(Arbol* hoja, int& altura, int cont) {
    if (!hoja) return;
    auxaltura(hoja->izq, altura, cont + 1);
    auxaltura(hoja->der, altura, cont + 1);
    if (eshoja(hoja) && cont > altura) altura = cont;
}

int alturafull(Arbol* hoja) {
    int altura = 0;
    auxaltura(hoja, altura, 1);
    return altura;
}

void auxnodos(Arbol* hoja, int& cont) {
    if (!hoja) return;
    cont++;
    auxnodos(hoja->izq, cont);
    auxnodos(hoja->der, cont);
}

int nodos(Arbol* hoja) {
    int cont = 0;
    auxnodos(hoja, cont);
    return cont;
}

Arbol* borrarx(Arbol* hoja, int num) {
    if (!hoja) return nullptr;

    if (num < hoja->dato)
        hoja->izq = borrarx(hoja->izq, num);
    else if (num > hoja->dato)
        hoja->der = borrarx(hoja->der, num);
    else {
        if (!hoja->izq && !hoja->der) {
            delete hoja;
            return nullptr;
        } else if (!hoja->izq) {
            Arbol* temp = hoja->der;
            delete hoja;
            return temp;
        } else if (!hoja->der) {
            Arbol* temp = hoja->izq;
            delete hoja;
            return temp;
        } else {
            Arbol* p = hoja->der;
            while (p->izq) p = p->izq;
            p->izq = hoja->izq;
            Arbol* temp = hoja->der;
            delete hoja;
            return temp;
        }
    }
    return hoja;
}

Arbol* podar(Arbol* hoja) {
    if (!hoja) return nullptr;
    hoja->izq = podar(hoja->izq);
    hoja->der = podar(hoja->der);
    delete hoja;
    return nullptr;
}

void preorden(Arbol* hoja) {
    if (!hoja) return;
    cout << hoja->dato << " ";
    preorden(hoja->izq);
    preorden(hoja->der);
}

void inorden(Arbol* hoja) {
    if (!hoja) return;
    inorden(hoja->izq);
    cout << hoja->dato << " ";
    inorden(hoja->der);
}

void posorden(Arbol* hoja) {
    if (!hoja) return;
    posorden(hoja->izq);
    posorden(hoja->der);
    cout << hoja->dato << " ";
}

void menu_recorridos() {
    char op;
    do {
        cout << "\n1. PreOrden\n2. InOrden\n3. PosOrden\n4. Salir\nOpcion: ";
        cin >> op;
        switch (op) {
            case '1': preorden(raiz); break;
            case '2': inorden(raiz); break;
            case '3': posorden(raiz); break;
        }
        cout << "\n";
    } while (op != '4');
}

void menu_busquedas() {
    int val;
    cout << "\nNumero: ";
    cin >> val;
    if (busqueda(raiz, val))
        cout << "Encontrado.\n";
    else
        cout << "No se encuentra.\n";
}

void menu_alturas() {
    char op;
    int val;
    do {
        cout << "\n1. Altura de un nodo\n2. Altura total del árbol\n3. Salir\nOpcion: ";
        cin >> op;
        switch (op) {
            case '1':
                cout << "Número: ";
                cin >> val;
                {
                    int h = alturax(raiz, val);
                    if (!h) cout << "No existe ese número.\n";
                    else cout << "Altura: " << h << "\n";
                }
                break;
            case '2':
                cout << "Altura total: " << alturafull(raiz) << "\n";
                break;
        }
    } while (op != '3');
}

void menu_nodos() {
    cout << "\nNúmero de nodos: " << nodos(raiz) << "\n";
}

void menu_podar() {
    char op;
    int val;
    do {
        cout << "\n1. Borrar un nodo\n2. Borrar todo el árbol\n3. Salir\nOpcion: ";
        cin >> op;
        switch (op) {
            case '1':
                cout << "Número: ";
                cin >> val;
                raiz = borrarx(raiz, val);
                cout << "Nodo borrado.\n";
                break;
            case '2':
                raiz = podar(raiz);
                cout << "Árbol borrado completamente.\n";
                break;
        }
    } while (op != '3');
}

int main() {
    char op;
    int val;
    inicializar();
    do {
        cout << "\nOpciones:\nI - Insertar\nR - Recorridos\nB - Buscar\nA - Alturas\nN - Número de nodos\nP - Podar\nS - Salir\nOpción: ";
        cin >> op;
        op = toupper(op);

        if (op == 'I') {
            cout << "Número: ";
            cin >> val;
            if (busqueda(raiz, val)) {
                cout << "Ya existe ese número.\n";
            } else {
                raiz = insertar(raiz, raiz, val);
            }
        } else if (vacio(raiz) && op != 'S') {
            cout << "El árbol está vacío.\n";
        } else {
            switch (op) {
                case 'R': menu_recorridos(); break;
                case 'B': menu_busquedas(); break;
                case 'A': menu_alturas(); break;
                case 'N': menu_nodos(); break;
                case 'P': menu_podar(); break;
            }
        }
    } while (op != 'S');

    cout << "Saliendo...\n";
    return 0;
}