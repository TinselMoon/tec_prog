#include <iostream>
#include <list>
#include <stdlib.h>
#include <time.h>
using namespace std;

namespace Campo{
class Animal{
private:
    int forca;
public:
    Animal(const int f = 0){forca = f;}
    virtual ~Animal(){forca = -1;}
    virtual const int getForca() const{return forca;}
    void operator--(){
        forca--;
    }
    void operator++(){
        forca++;
    }
    virtual void executar() = 0;
};

class Formiga : public Animal{
private:
    bool ferrao;
public:
    Formiga(const int f = 0) : Animal(f), ferrao((rand() % 100 + 1) <= 10 ? true : false){}
    ~Formiga(){ferrao = 0;}
    void setFerrao(const bool f){ferrao = f;}
    const bool getFerrao() const{return ferrao;}
    void executar(){
        int chance = rand() % 100 + 1;
        if(chance <= 60){
            operator++();
        }
        else{
            operator--();
        }
    }
};

class Formigal{
private:
    list<Formiga*>forms;
    list<Formiga*>::iterator it;
public:
    Formigal(){
        forms.clear();
    }
    ~Formigal(){
        for(primeiro(); ultimo() != true; ){
            eliminar();
        }
        forms.clear();
    }
    void primeiro(){
        it = forms.begin();
    }
    void operator++(){
        it++;
    }
    Formiga* atual() const{
        return (*it);
    }
    void eliminar(){
        delete (*it);
        it = forms.erase(it);
    }
    const bool ultimo() const{
        if(it == forms.end()){
            return true;
        }
        return false;
    }
    void incluir(Formiga* p){
        forms.push_back(p);
    }
    void executar(){
        for(primeiro(); ultimo() != true; operator++()){
            atual()->executar();

        }
    }
};

class Tamandua : public Animal{
private:
    Formigal* pforms;
public:
    Tamandua(const int f = 0) : Animal(f), pforms(nullptr){}
    ~Tamandua(){pforms = nullptr;}
    void setForms(Formigal* pF){
        pforms = pF;
    }
    void executar(){
        for(pforms->primeiro(); pforms->ultimo() != true;){
            if(pforms->atual()->getForca() < 100 || pforms->atual()->getFerrao() == false){
                pforms->eliminar();
                operator++();
            }
            else{
                pforms->operator++();
            }
        }
    }
};

class Habitat{
private:
    Formigal* pForms;
    Tamandua* pTaman;
    const int maxforms;
    int contforms;

    void criarAnimais(){
        pForms = new Formigal();
        if(pForms == nullptr){
            cerr << "Erro com ponteiros" << endl;
            return;
        }
        for(; contforms < maxforms; contforms++){
            Formiga* pF = nullptr;
            pF = new Formiga((contforms+1)*10);
            if(pF == nullptr){
                cerr << "Erro ao criar formiga" << endl;
                return;
            }
            pForms->incluir(pF);
        }
        pTaman = new Tamandua((contforms+1)*10);
        if(pTaman == nullptr){
            cerr << "Erro ao criar tamandua" << endl;
            return;
        }
        pTaman->setForms(pForms);
    }
    void executar(){
        pForms->executar();
        pTaman->executar();
        cout << "Força do tamanduá: " << (pTaman->getForca()) << endl;
        int formigas = 0;
        for(pForms->primeiro(); pForms->ultimo() != true; pForms->operator++()){
            formigas++;
        }
        cout << "Sobreviveram " << formigas << " após a execução" << endl;

    }
public:
    Habitat() : maxforms(20), pForms(nullptr), pTaman(nullptr), contforms(0){
        criarAnimais();

        executar();
    }
    ~Habitat(){}
};

}

using namespace Campo;

int main(){
    srand(time(nullptr));
    Habitat habitat;
    return 0;
}
