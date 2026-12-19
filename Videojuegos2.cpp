#include <iostream>
using namespace std;

struct Item
{
    string nombre;
    string tipo;
    int valor;
};

void showInventario(Item* inventario, int cantidad);
void aggItem(Item* &inventario, int &cantidad);
void elimItem(Item* &inventario, int &cantidad);

int main(){
   int cantidad = 0;
   Item* inventario = nullptr;

   int opcion;
   do
   {
    cout << "\n--- Menú de Inventario ---\n";
        cout << "1. Agregar item\n";
        cout << "2. Ver inventario\n";
        cout << "3. Eliminar item\n";
        cout << "4. Salir\n";
        cout << "Seleccione una opción: ";
        cin >> opcion;
        
        switch (opcion)
        {
        case 1: 
            showInventario(inventario,cantidad);
            break;
        
        case 2:
            aggItem(inventario,cantidad);
            break;
        
        case 3: 
            elimItem(inventario,cantidad);
            break;
        }
   } while (opcion != 4);

   delete[] inventario;

   return 0;
}

