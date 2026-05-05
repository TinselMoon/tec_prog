#include <iostream>
#include <cstdlib>
#include <ctime>
#include <set>
using namespace std;

namespace Outrora{

class Humanus{
private:
    short int idade;
protected:
    bool flag;
    virtual void informar() const{
        cout << "Idade: " << idade << endl;
    }
    void operator++(){
        idade++;
    }
    const int getIdade() const{return idade;}
public:
    Humanus(const bool flg = false) : idade(rand() % 31), flag(flg){}
    virtual ~Humanus(){ idade = -1; flag = false;}
    const bool getFlag() const{return flag;}
    virtual void envelhecer() = 0;
};

class Sapiens : virtual public Humanus{
private:
    bool xy;
    static short int cont;
    static short int soma_idade;
public:
    Sapiens(const bool flg = false) : Humanus(flg), xy(rand() % 10 < 4){
        cont++;
        soma_idade += getIdade();
    }
    virtual ~Sapiens(){xy = false;}
    const bool getXY() const {return xy;}
    void envelhecer(){
        operator++();
        cout << "Idade : " << getIdade() << endl;
        soma_idade++;
    }
    static const int getMediaIdade(){
        if(cont > 0){
            return soma_idade/cont;
        }
        return 0;
    }
    const int getIdade() const{
        return Humanus::getIdade();
    }
};

short int Sapiens::cont = 0;
short int Sapiens::soma_idade = 0;

class Hibrido;

class Neandertal : virtual public Humanus{
private:
    bool xx;
public:
    Neandertal(const bool flg = false) : Humanus(flg), xx(rand() % 10 < 6){}
    virtual ~Neandertal(){xx = false;}
    void envelhecer(){
        if(xx){
            operator++();
        }
        else{
            operator++();
            operator++();
        }
        informar();
    }
    Hibrido* misegenar(Sapiens &pSap);
};


class Hibrido : public Sapiens, public Neandertal{
private:
    bool saudavel;
protected:
    void informar() const{
        cout << "HIBRIDO: Idade: " << getIdade() << ", Saudável: " << (saudavel ? "Sim" : "Não") << endl;
    }
public:
    Hibrido(const bool flg = true) : Humanus(flg), Sapiens(), Neandertal(), saudavel(rand() % 1000 < 999){}
    ~Hibrido(){
        informar();
        saudavel = false;
    }
    void envelhecer() {
        if (getXY()) {
            Sapiens::envelhecer();
        } else {
            Neandertal::envelhecer();
        }
    }
};

Hibrido* Neandertal::misegenar(Sapiens &pSap){
    if(pSap.getXY() && xx && (pSap.getIdade() > 20) && (getIdade() > 20)){
        Hibrido* pH = new Hibrido(true);
        if(pH == nullptr){
            cout << "Erro ao alocar memoria dinamicamente" << endl;
            return nullptr;
        }
        return pH;
    }
    return nullptr;
}

class Sociedade{
private:
    Sapiens sapi[5];
    Neandertal neandi[5];
    set<Humanus*>humani;

    void misegenar(){
        Hibrido* pH = nullptr;
        for(int i = 0; i < 5; i++){
            pH = neandi[i].misegenar(sapi[i]);
            if(pH != nullptr){
                humani.insert(static_cast<Humanus*>(pH));
            }
        }
    }
    void desalocar(){
        for(set<Humanus*>::iterator it = humani.begin(); it != humani.end(); it++){
            if((*it)->getFlag()){
                delete (*it);
            }
        }
        humani.clear();
    }
public:
    Sociedade(){
        for(int i = 0; i < 5; i++){
            humani.insert(static_cast<Humanus*>((sapi + i)));
        }
        for(int i = 0; i < 5; i++){
            humani.insert(static_cast<Humanus*>((neandi + i)));
        }
    }
    virtual ~Sociedade(){
        desalocar();
    }
    void executar(){
        int X = Sapiens::getMediaIdade();
        for(int i = 0; i < X; i++){
            misegenar();
            for(set<Humanus*>::iterator it = humani.begin(); it != humani.end(); it++){
                (*it)->envelhecer();
            }

        }
    }
};

}

using namespace Outrora;

int main(void){
    srand(time(nullptr));
    Sociedade primitiva;
    primitiva.executar();
    return 0;
}
