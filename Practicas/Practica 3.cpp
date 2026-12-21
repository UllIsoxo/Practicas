#include <iostream>
#include <random>
#include <string>
#include <limits>

using namespace std;


    string nombre(int c) {
        switch (c) {
            case 1: return "piedra";
            case 2: return "papel";
            case 3: return "tijeras";
            default: return "No valido";
        }
    }

    int selection(int playerChoose, int pcChoose) {
    if (playerChoose == pcChoose) return 0;
    if (playerChoose == 1 && pcChoose == 3) return 1;
    if (playerChoose == 2 && pcChoose == 1) return 1;
    if (playerChoose == 3 && pcChoose == 2) return 1;
    return 2;
}

    int main() {
        random_device rd;
        mt19937 gen(rd());
        uniform_int_distribution<int> election(1, 3);
        

        int playerCount = 0;
        int pcCount = 0;
        int rounds = 0;

    while (playerCount < 2 && pcCount < 2){
        rounds++;

        int playerChoose = 0;
        int pcChoose = election(gen);
        cout << "cual es tu eleccion?" << endl;
        cout << "1 Piedra 2 Papel 3 Tijeras" << endl;

        while (!(cin >> playerChoose) || !(playerChoose >= 1 && playerChoose <= 3)){
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            
            cout << "Caracter/opcion no valid@ \n";
            cout << "cual es tu eleccion?" << endl;
            cout << "1 Piedra 2 Papel 3 Tijeras" << endl;
        }
        cin.ignore(numeric_limits<streamsize>::max(), '\n');


        cout << "Elegiste: " << nombre(playerChoose) << endl;
        cout << "El pc eligió: " << nombre(pcChoose) << endl;

        int winFor = selection(playerChoose, pcChoose);

        if (winFor == 1){
            cout << "Ganaste la ronda :)" << endl;
            playerCount++;
        }
        
        else if (winFor == 2){
            cout << "perdiste la ronda :(" << endl;
            pcCount++;
        }

        else{
            cout << "Empate ._." << endl;
        }

        cout << "Ganadas: " << playerCount << endl;
        cout << "Perdidas: " << pcCount << endl;
        cout << "Ronda: " << rounds << endl;
        }

        if (playerCount == 2){
            cout << "Ganaste el Bo3!!! :D" << endl;
        }
        else{
            cout << "Perdiste el Bo3!!! D:" << endl;
        }
        
        cout << "Rondas jugadas: " << rounds << endl;
        
        return 0;
    }