#include <iostream>
#include <random>

using namespace std;

    int main(){
        random_device rd;
        mt19937 gen(rd());
        uniform_int_distribution<int> cartas(1,100);
        int secreto = cartas(gen);
        cout << secreto << endl;
        bool gano = false;

        int contador = 0;

        for (int i = 0; i < 7; i++){

            contador++;
            cout << "intento no. " << contador << endl;
            cout << "puchale un numero del 1 al 100 :)" << endl;
            
            int jugador;
            cin >> jugador;

            if(jugador == secreto){
                cout << "le atinaste we" << endl;
                gano = true;
                break;
            }
            else if(jugador > secreto){
                    cout << "es menor we" << endl;
                }
            else{
                    cout << "es mayor we" << endl;
            }

        }
        if (gano)
        {
            cout << "ganaste :D" << endl;
            cout << "usaste: "<< contador << " intentos" << endl;
        }
        else
        {
            cout << "prediste :<" << endl;
            cout << "el numero era: " << secreto << endl;
            cout << "usaste: "<< contador << " intentos" << endl;
        }
        return 0;
    }
