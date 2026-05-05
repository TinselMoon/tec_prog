#include <iostream>
#include <cstdlib>
#include <ctime>
#include <set>
using namespace std;

namespace Mundo{

class Inseto{
private:
    int energia;
    static int cont_inseto;
    virtual void variar() = 0;
protected:
    void informar_energia() const{
        cout << "Energia do inseto: " << energia << endl;
    }
public:
    Inseto(){
        cont_inseto++;
        energia = cont_inseto;
    }
    virtual ~Inseto(){
        energia = 0;
    }
    const int getEnergia() const{return energia;}
    void operator--(){energia--;}
    const bool operator>(Inseto &I) const{
        if(energia > I.getEnergia()){
            return true;
        }
        return false;
    }
    virtual void executar(){}
};

int Inseto::cont_inseto = 0;

class Abelha : public Inseto{
private:
    bool ferrao;
    void variar(){
        ferrao = !ferrao;
        informar_energia();
    }
public:
    Abelha() : Inseto(), ferrao(false){
        if(rand() % 100 < 50){
            ferrao = true;
        }
    }
    ~Abelha(){ferrao = false;}
    void setFerrao(const bool f){
        ferrao = f;
    }
    const bool getFerrao() const{return ferrao;}
    void executar(){
        variar();
    }
};

class Formiga : public Inseto{
private:
    Abelha* pAbelha;
    void interagir(){
        if(!(pAbelha->getFerrao()) && operator>(*pAbelha)){
            pAbelha->operator--();
        }
    }
    void variar(){
        if(rand()%100 < 10){
            operator--();
            informar_energia();
        }
    }
public:
    Formiga() : Inseto(), pAbelha(nullptr) {}
    ~Formiga(){}
    void setAbelha(Abelha* pAb){
        pAbelha = pAb;
    }
    Abelha* getAbelha() const{
        return pAbelha;
    }
    void executar(){
        interagir();
        variar();
    }
};

class Colonia{
private:
    set<Inseto*>conj;
public:
    Colonia() : conj(){}
    ~Colonia(){
        for(set<Inseto*>::iterator it = conj.begin(); it != conj.end(); it++){
            delete (*it);
        }
        conj.clear();
    }
    void incluir(Inseto* p){
        conj.insert(p);
    }
    void executar(){
        for(set<Inseto*>::iterator it = conj.begin(); it != conj.end(); it++){
            (*it)->executar();
        }
    }
};

class Habitat{
private:
    Colonia *pColonia;
    void criarInsetos(){
        for(int i = 0; i < 20; i++){
            Abelha *pA = nullptr;
            pA = new Abelha();
            if(pA == nullptr){
                cerr << "Erro ao alocar memória dinâmicamente" << endl;
                return;
            }
            Formiga *pF = nullptr;
            pF = new Formiga();
            if(pF == nullptr){
                cerr << "Erro ao alocar memória dinâmicamente" << endl;
                return;
            }
            pF->setAbelha(pA);
            pColonia->incluir(static_cast<Inseto*>(pF));
            pColonia->incluir(static_cast<Inseto*>(pA));
        }
        for(int i = 0; i < 20; i++){
        }

    }
public:
    Habitat(){
        pColonia = new Colonia();
        if(pColonia == nullptr){
            cerr << "Erro ao alocar memória dinâmicamente" << endl;
            return;
        }
        criarInsetos();
        executar();
    }
    ~Habitat(){
        delete pColonia;
        pColonia = nullptr;
    }
    void executar(){
        pColonia->executar();
    }
};

}

using namespace Mundo;

int main(void){
    srand(time(nullptr));
    Habitat habitat;
    return 0;
}
