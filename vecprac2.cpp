#include <iostream>

int main() {
    // Declaración e inicialización de variables y punteros
    int i = -10;
    int* pint = &i;             // Puntero inicializado con la dirección de i
    long long l = 15;
    long long* plong = &l;      // Puntero inicializado con la dirección de l
    float f = 292.08f;
    float* pfloat = &f;         // Puntero inicializado con la dirección de f
    double d = 303.444;
    double* pdouble = &d;       // Puntero inicializado con la dirección de d
    char c = 'g';
    char* pchar = &c;           // Puntero inicializado con la dirección de c
    int vec[100] = {0};         // Arreglo inicializado a 0 para evitar valores indefinidos

    // Impresión de tamaño, dirección y valor para cada variable
    std::cout << "variable int : tam.bytes=" << sizeof(i) << "\t&dir.i=" << (void*)&i << "\t*valor: " << *pint << "\n";
    std::cout << "variable long : tam.bytes=" << sizeof(l) << "\t&dir.l=" << (void*)&l << "\t*valor: " << *plong << "\n";
    std::cout << "variable float : tam.bytes=" << sizeof(f) << "\t&dir.f=" << (void*)&f << "\t*valor: " << *pfloat << "\n";
    std::cout << "variable double : tam.bytes=" << sizeof(d) << "\t&dir.d=" << (void*)&d << "\t*valor: " << *pdouble << "\n";
    std::cout << "variable char : tam.bytes=" << sizeof(c) << "\t&dir.c=" << (void*)&c << "\t*valor: " << *pchar << "\n";

    // Impresión para los primeros dos elementos del arreglo (ejemplo)
    std::cout << "variable array[0] : tam.bytes=" << sizeof(vec[0]) << "\t&dir.vec[0]=" << (void*)&vec[0] << "\t*valor: " << vec[0] << "\n";
    std::cout << "variable array[1] : tam.bytes=" << sizeof(vec[1]) << "\t&dir.vec[1]=" << (void*)&vec[1] << "\t*valor: " << vec[1] << "\n";

    return 0;
}