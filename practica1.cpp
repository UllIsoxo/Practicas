#include<iostream>
#include<string>

int main(){
    std:: string nombre;
    std:: cout << "cual es tu nombre?";
    std:: getline(std:: cin, nombre);
    std:: cout << "encantado" << nombre << std::endl;
    return 0;
}