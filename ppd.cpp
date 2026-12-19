#include <iostream>

// declarar arriba del "using namespace std;" es para declarar constantes, es decir a nivel de pre procesador 
#define PI 3.1416 // se declaran empezando con "#define", posteriormente se le agrega el nombre y valor a la constante
#define multiplicacion(a,b) a*b //tambien se usa para declarar macros/procesos, es decir: #define nombre del proceso(variables)proceso

using namespace std; 

int main(){
    // vairable de tipo entero
    int entero = 44;
    cout << entero;

    //variable tipo flotante
    float decimal = 3.141562;
    cout << "\n";
    cout << decimal;

    // variable de tipo doble
    double doble = 2.342682;
    cout << "\n";
    cout << doble;

    // variable de tipo char (solo muestra un caracter, NO se usa para cadenas de texto)
    char letra = 'G';
    cout << "\n";
    cout << letra;
    return 0;

    //variable tipo booleano (true/false), su muestra de true/false es de true = 1 y false = 0
    bool booleano = true; // se pueden usar "0 & 1" en lugar de "false & true"
    cout << 'n';
    cout << booleano;

    float altura = 3.141562;
    cout << "\n";
    altura = 5;
    cout << altura << "\n";

    // const es un tipo de dato compuesto, es decir, se pueden usar "const" compuesta con otro tipo de dato, es decir: const int, const bool, const float, etc.
    const double GRAVITY = 9.81; //"const" hace que el tipo de dato no se puede cambiar (es decir no se puede modificar)
    cout << GRAVITY << "\n";
    cout << PI << endl;

    //operadores matematicos
    int a = 20;
    float b = 10;
    cout << a + b;
    cout << a - b;
    cout << a * b;
    cout << a / b;

    //operadores condicionales tipo: !, ==, ||, &&
    int a, b, c ,d;
    bool respuesta;
    a=5;
    b=10;
    c=15;
    d=20;
    respuesta = !(b>a || d==c);
    int p = 5;
    int q = 8;
    
    //condicionales tipo: if, else
    if(p>q){
        cout << "p es mayor que q";
    }else if(p<q){ //"else if" es un if anadido es decir, si no se cumple la condicion inicial, "else if()" es una segunda sentencia condicionada en los "()"
        cout << "q es mayor que p";
    }
    
    cout << respuesta;
    int opcion = 0;
    cout << "ingresa una opcion";
    cin >> opcion;
    switch (opcion){ // en funcion de "cin >> opcion" es decir del numero tecleado (en este caso 1, 2, 3) es que se va a ejecutar algun caso (case)
    case 1:
        cout << "elegiste la opcion 1";
        break; //corta la linea de codigo
    case 2:
        cout << "elegiste la opcion 2";
        break;
    case 3:
    cout << "elegiste la opcion 3";
    break;
    default:
        break;
    }
    int Multiplicacion = multiplicacion(7,8); // hacemos que la variable (entero en este caso) llame a la macro definida en el pre procesador, se le asignan las variables "a", "b"
    cout << Multiplicacion; // se llama a imprimir la variable y por consecuencia el resultado de la macro

    return 0;
}