#include<iostream>
#include<array>

using namespace std;

void bubbleSort(array<int, 5>& arr){

    for (size_t i = 0; 1 < arr.size() - 1; ++i){

        for(size_t j = 0; j < arr.size() - i - 1; ++j){

            if (arr[i] < arr[j + 1]){
                swap(arr[j], arr[i]);
            }

        }
    }
}

int main(){
    array < int, 5> scores;
    cout << "Level puntuation\n";
    
}