#include <iostream>
using namespace std;

void suma(int a = 5); //al usar void la funcion no retorna ningun valor
// tiene que tener parametros por defecto en caso de no recibir ningun parametro, es decir tiene que tener algo dentro (string, variables, operaciones, etc.) 

int main(){

    suma(2); /*llamado de funcion  UNICAMENTE LOS "void" TIENEN ESTA FORMA DE DECLARARSE DENTRO DEL MAIN, dentro del parentesis 
    se escribe el tipo de dato: string, variable, operacion, etc. (este es el parametro)*/
    
    int c = 1;
    while (c <= 100){ //ciclo estilo while (mientras), es decir se va a repetir y entre parentesis "()" la condicionante de repeticion del ciclo
       cout << c <<endl;
       c++; //iterador para sumar +1 en cada fin de ciclo, es decir pase de 1 a 1+1...n+1  de manera exponencial (su limite solo son condicionantes que se encuentran entre "()")
    }
    
    int k = 15;
    do //este ciclo "do-while" ejecuta el codigo primero y despues pregunta si se cumple la condicion 
    {
        cout << k << endl;
        k++;

    } while (k <= 80);


    for (double i = 0; i < 10; i++) //el ciclo consta de 3 partes, ciclo "for" (inicializacion "int/float/double i"; condicion "i <=/>= n"; actualizacion "i++")
    {
       cout << i * 2  << endl; //codigo que se ejercuta
    }
    
    // arrays/arreglos (combinados con ciclos "for")
    int array[]= {8,9,3,23,50,9,7}; //se declara de estaforma: int/double/float "x" [] = {o, 1, 2, 3..., n}(hablando de los espacios que ocupa en la memoria, NO DE SU CONTENIDO)
    for (int i = 0; i <=7; i++)    
    {
        cout << array [i] << endl;
    }
    
    int ScreaMy [] = {1, 2, 3, 4, 5};
    for (int  i = 0; i < 5; i++)
    {
        cout << ScreaMy[i] << endl;
    }

    int snappi [8], x; // poner el numero dentro de los corchetes del arreglo determina cuantos espacios tendra el arreglo
        for (int  y = 0; y < 9; y++)
        {
            cout << "ingrese los datos" << endl;
            cin >> x; // "x" al ser una variable, lo que determina es la entrada de valores por cada espacio de memoria (0...n) es decir 0(3), 1(9), 2(7) ... n(x)
            snappi[y]= x; //con relacion a "y" el arreglo se va a capturar 9 veces, entonces "y" hace el ciclado de caputara y "x" el cilado de entradas en la memoria
        }
        for (int  i = 0; i < 9; i++) /* este es el ciclo de muestreo del arreglo, es decir 1er ciclo es para almacenar y capturar datos, y el segundo es 
        para la impresion (mostrar en pantalla) de la informacion almacenada del 1er ciclo*/
        {
            cout << snappi[i] << endl;
        }


    int size = 0, v = 0, suma = 0;
    cout << "Notas a registrar" << endl;
    cin >> size;
    
    int notes[size];
    for (int x = 0; x < size; x++)
    {
       cout << "ingresa la nota #" << x+1 << ":";
       cin >> v;
       notes[x] = v;
       suma += notes[x];
    }
    cout << "Tu promedio es: " << (float) suma/size;

    return 0;
}

void sunma (int b){ // los void no se usan dentro del "int main(){}", recibe (string, variables, operaciones, etc.)
    cout << b * 7;
}