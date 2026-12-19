#include <iostream>
#include <random>

using namespace std;

int main(){
    random_device rd;
    mt19937 gen(rd());
    uniform_int_distribution<int> cartas(1,100);

    int numero = cartas(gen);
    int contador = 0;
    //cout << numero << endl;
    bool gano = false;
    
    for ( int i = 0; i < 7; i++){

        contador++;
        int jugador;
        cout << "intento no. " << contador << endl;
        cout << "ingresa un numero: " << endl;
        cin >> jugador;

        if (jugador == numero){
            cout << "ganaste" << endl;
            gano = true;
            break;
        }
        else if (jugador < numero){
            cout << "es mayor we" << endl;
        }
        else{
            cout << "es menor we" << endl;
        }

    }
    if (gano == false){
            cout << "perdite we" << endl;
            cout << "el numero era: " <<  numero << endl;
    }
    cout << "No. de intentos usados: " << contador << endl;
    return 0;
}