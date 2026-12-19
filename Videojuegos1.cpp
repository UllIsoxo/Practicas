#include <iostream> 
 using namespace std;
 struct Character
 {
    char name [15];
    int healthPoints;
    int attack;
    int defense;
 };

 void showCharacter(Character character[5], int cantidad);
 void modifyCharacter(Character &p);
 
 int main(){
    int cantidad = 5;
    Character character[cantidad];

    for (int i = 0; i <= 5; i++)
    {
        cout << "Name character " << i+1 << ":"<< endl;
        cin >> character[i].name;
        cout << "Health Points" << endl; cin >> character[i].healthPoints;
        cout << "Attack" << endl; cin >> character[i].attack;
        cout << "Defense" << endl; cin >> character[i].defense;
    }
    
    showCharacter (character, cantidad);
    
    int index;
    cout << "Number of character to modify 1.-" << cantidad << endl;
    cin >> index;
    
    modifyCharacter(character[index - 1]);
    showCharacter (character, cantidad);

    return 0;
 }

 void showCharacter(Character character[], int cantidad){
    cout << "\n Character list \n";
    for (int i = 0; i <= 5; i++)
    {
        cout << 1+i << ". " << character[i].name
        << "Health points: " << character[i].healthPoints
        << "Attack: " << character[i].attack
        << "Defense: " << character[i].defense << endl;

    }
 }
 void modifyCharacter (Character &p) {
    cout << "New hp stats: ";
    cin >> p.healthPoints;
    cout << "New hp stats: ";
    cin >> p.attack;
    cout << "New hp stats: ";
    cin >> p.defense;
}
 