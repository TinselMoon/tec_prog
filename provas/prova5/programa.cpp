#include <iostream>
#include <vector>
#include <time.h>
#include <stdlib.h>
using namespace std;

namespace Mitologico{

class Mito{
private:
    short int id;
protected:
    bool vivo;
    void informar() const{cout << id << endl;}
    static int cont_id;
public:
    Mito(const bool v = true){vivo = v; cont_id++; id = cont_id;}
    virtual ~Mito(){}
    const int getId() const{return id;}
    void setVivo(const bool v){vivo = v;}
    const bool getVivo() const{return vivo;}
    virtual void lutar(Mito* pm) = 0;
};

int Mito::cont_id = 0;

class Godzilla : public Mito{
private:
    short int idade;
    short int irritado;
public:
    Godzilla(const bool v = true) : Mito(v), idade(rand() % 1001), irritado(1000-idade){}
    ~Godzilla(){}
    const int getIdade() const{return idade;}
    const int getIrritado() const{return irritado;}
    void lutar(Mito *pm){
        informar();
        pm->lutar(static_cast<Mito*>(this));
    }
};

class KingKong : public Mito{
private:
    static vector<KingKong*>kings;
    bool lider;
public:
    KingKong(const bool v = true) : Mito(v){
        lider = kings.empty();
        considerar(this);
    }
    ~KingKong(){
        for(auto it = kings.begin(); it != kings.end(); ++it){
            if(*it == this){
                kings.erase(it);
                break;
            }
        }
    }
    void lutar(Mito *pm){
        informar();
        Godzilla *pg = dynamic_cast<Godzilla*>(pm);
        if(pg == nullptr){
            cerr << "Erro ao executar dynamic_cast" << endl;
            return;
        }
        if(pg->getVivo() && vivo && (pg->getIdade() < 500) && (pg->getIrritado() > 100) ){
            int kings_vivos = 0;
            bool lider_vivo = false;
            for(vector<KingKong*>::iterator it = kings.begin(); it != kings.end(); it++){
                if((*it)->getVivo())
                    kings_vivos++;
                if((*it)->lider)
                    lider_vivo = true;
            }
            if(kings_vivos > 2){
                pm->setVivo(false);
            }
            if(kings_vivos < 3){
                int i = 0;
                for(vector<KingKong*>::iterator it = kings.begin(); it != kings.end(); it++){
                    if((*it)->lider && (*it)->getVivo()){
                        if(rand() % 100 <= 50){
                            (*it)->setVivo(false);
                        }

                    }
                    else if((*it)->getVivo()){
                        if(i < kings_vivos){
                            (*it)->setVivo(false);
                            i++;
                        }
                    }
                }
            }
        }
    }
    static void considerar(KingKong* pk){
        kings.push_back(pk);
    }
};

vector<KingKong*> KingKong::kings;

class Alado : public Godzilla{
private:
    bool idoso;
public:
    Alado(const bool flg = true) : Godzilla(flg){
        if(getIdade() > 700)
            idoso = true;
        else
            idoso = false;
    }
    ~Alado(){}
    void lutar(Mito* pm){
        if(!idoso){
            Godzilla::lutar(pm);
        }
    }
    bool operator>(Godzilla &gz){
        if(getIdade() > gz.getIdade())
            return true;
        return false;
    }
};

class Ilha{
private:
    Godzilla g;
    Alado a;
    KingKong *pkings[5];
    
    void criarKings(const short int x){
        KingKong **p = pkings;
        for(int i = 0; i < 5; i++){
            if(rand() % 101 <= x){
                (*p) = new KingKong();
                if((*p) == nullptr){
                    cerr << "Erro ao alocar memória dinamicamente" << endl;
                    return;
                }
                p++;
            }
        }
    }
public:
    Ilha(const short int x = 50) : g(), a(){
        for(int i = 0; i < 5; i++){
            pkings[i] = nullptr;
        }
        criarKings(x);
    }
    ~Ilha(){
        for(int i = 0; i < 5; i++){
            if(pkings[i] != nullptr){
                delete pkings[i];
                pkings[i] = nullptr;
            }
        }
    }
    void combater(){
        if(a > g){
            cout << "O Alado é mais velho que o Godzilla" << endl;
        }
        for(int i = 0; i < 5; i++){
            if(pkings[i] != nullptr){
                g.lutar(static_cast<Mito*>(pkings[i]));
            }
        }
        for(int i = 0; i < 5; i++){
            if(pkings[i] != nullptr){
                a.lutar(static_cast<Mito*>(pkings[i]));
            }
        }
    }
};

}
using namespace Mitologico;

int main(void){
    srand(time(nullptr));
    Ilha perdida(70);
    perdida.combater();
    return 0;
}
