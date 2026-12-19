#include <iostream>
using namespace std;

void burbuja (int vec[], int n) {
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            if (vec[j] > vec[j + 1]) {
                int t = vec[j];
                vec[j] = vec[j + 1];
                vec[j + 1] = t;
            }
        }
    }
}

int main() {
    int vector[5];

    cout << "Introduce 5 enteros:\n";
    for (int i = 0; i < 5; ++i) {
        cin >> vector[i];
    }

    cout << "\nOriginal: ";
    for (int i = 0; i < 5; ++i) {
        cout << vector[i] << " ";
    }

    burbuja(vector, 5);

    cout << "\nOrdenado:  ";
    for (int i = 0; i < 5; ++i) {
        cout << vector[i] << " ";
    }
    cout << "\n";

    return 0;
}
