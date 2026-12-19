#include <iostream>
#include <random>
#include <limits>

using namespace std;
int main(){
    random_device rd;
    mt19937 gen(rd());
    uniform_int_distribution<int> dano(1,15);

    int bvidaJugador = 100;
    int vidaJugador = 100;
    int vidaEnemigo = 80;
    int curas = 30;
    int curasUsadas = 0;
    int decay = 0;
    int increaseDecay = 0;
    bool defender = false;

    while (vidaJugador > 0 && vidaEnemigo > 0){

        int opcion = 0;
        int danoJugador = dano(gen);
        int danoEnemigo = dano(gen);

        cout << "1 atacar" << endl;
        cout << "2 defender" << endl;
        cout << "3 sanar" << endl;
        cout << "curas usadas: " << curasUsadas << endl;

        while (!(cin >> opcion)) {
            
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Caracter no valido \n";
            }

        switch (opcion){

        case 1:{
                vidaEnemigo -= danoJugador;
        }
                break;
        case 2:{
            defender = true;
        }
            break;
        case 3:{
            vidaJugador+= curas;
            curasUsadas++;
        }
            
            break;
            
        default:
            cout << "opcion no valida" << endl;
            danoEnemigo = 0;
            break;
        }

        if (vidaJugador > bvidaJugador) {
            increaseDecay++;
            decay += increaseDecay;
            vidaJugador -= decay;

            if (vidaJugador < bvidaJugador) {
                vidaJugador = bvidaJugador;
            }
        }

        if (defender == true) {
            danoEnemigo = danoEnemigo / 4;
        }
        if (vidaEnemigo > 0) {
            vidaJugador -= danoEnemigo;
        }

        if (vidaJugador <= bvidaJugador) {
            increaseDecay = 0;
            decay = 0;
        }

        
        if(vidaEnemigo < 0){
            vidaEnemigo = 0;
        }
        if(vidaJugador < 0){
            vidaJugador = 0;
        }
        
        defender = false;
        cout << "Vida restante del jugador: " << vidaJugador << endl;
        cout << "Vida restante del enemigo: " << vidaEnemigo << endl;
        
        }
        if (vidaJugador > 0 && vidaEnemigo == 0){
            cout << "ganaste :D" << endl;
        }
        else {
            cout << "prediste D:" << endl;
        }

    return 0;
}
