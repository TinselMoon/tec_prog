#include "lista.h"
#include <string.h>
#include <iostream>
using namespace std;
using namespace MinhasFuncs;

class Pessoa{
    int idade;
    string name;
public:
    Pessoa(){
        idade = 0;
        name = "";
    }
    ~Pessoa(){};
    
    void setAge(int num){idade = num;}
    void setName(string n){name = n;}

    int getAge(){
        return idade;
    }

    string getName(){
        return name;
    }
};

int main(void){
    Pessoa v1, v2, v3, v4;
    v1.setName("Vitor Colatusso Castro da Cruz");
    v1.setAge(21);
    v2.setName("Gabriel Colatusso Castro da Cruz");
    v2.setAge(19);
    v3.setName("Denise Eurich Colatusso");
    v3.setAge(48);
    v4.setName("Jocelito Buch Castro da Cruz");
    v4.setAge(51);
    Lista<Pessoa> pessoas;
    pessoas.insert(&v1);
    pessoas.insert(&v2);
    pessoas.insert(&v3);
    pessoas.insert(&v4);
    for(int i = 0; i < 4; i++){
        cout << pessoas[i]->getName() << endl;
        cout << pessoas[i]->getAge() << endl;
    }
}
