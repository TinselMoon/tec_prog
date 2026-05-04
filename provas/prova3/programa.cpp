#include <iostream>
#include <vector>
using namespace std;

namespace agentes{
class Agente{
private:
    static int cont_idade; //OK
    int idade; //OK
protected:
    virtual void operator++() = 0; //IMPLEMENTAR NA CLASSE DERIVADA
public:
    Agente() {
        idade = cont_idade;
        cont_idade++;
    } //OK
    virtual ~Agente(){}
    void setIdade(const int i) {idade = i;} //OK
    const int getIdade() const {return idade;} //OK
    virtual const float getForca() const = 0; //IMPLEMENTAR NA CLASSE DERIVADA
    virtual void agir() = 0; //IMPLEMENTAR NA CLASSE DERIVADA
};

int Agente::cont_idade = 21;

class Secreto : public Agente{
private:
    float forca; //OK
protected:
    void operator++(){
        setIdade(getIdade() + 1);
        forca++;
    }
public:
    Secreto(const float vez = 0.0) : Agente(), forca((float) getIdade() - vez){
        forca = vez;
    }
    ~Secreto(){}
    void agir(){
        operator++();
    }
    const float getForca() const{
        return forca;
    }

};

class Espiao;

class Vetor{
private:
    vector<Agente*>VET;
    Agente* pAgente;
public:
    Vetor(Agente* pA = nullptr) : VET(){
        pAgente = pA;
        VET.clear();
    }
    ~Vetor(){
        pAgente = nullptr;

        //IMPLEMENTAR LIMPEZA DE MEMORIA
        for(vector<Agente*>::iterator it = VET.begin(); it != VET.end(); it++){
            delete (*it);
        }

        VET.clear();
    }
    void percorrer(){
        float fE = pAgente->getForca();
        for(vector<Agente*>::iterator it = VET.begin(); it != VET.end();){
            Secreto* p = dynamic_cast<Secreto*>((*it));
            if(p == nullptr){
                cerr << "Erro com ponteiro nulo" << endl;
                return;
            }
            if(p->getForca() < fE || p->getIdade() > 40){
                cout << "Agente Secreto neutralizado: " << (*it) << endl;
                delete (*it);
                it = VET.erase(it);
            }
            else{
                p->agir();
            }
        }
    }
    void incluir(Agente* p){
        VET.push_back(p);
    }
    const int getTamanho() const{
        return VET.size();
    }
};

class Espiao : public Agente{
private:
    Vetor Secres;
    const int forca;
protected:
    void operator++(){
        setIdade(getIdade() + 1);
    }
public:
    Espiao() : Agente(), Secres(static_cast<Agente*>(this)), forca(50){

    }
    ~Espiao(){

    }
    void incluirSecreto(Secreto* p){
        Secres.incluir(static_cast<Agente*>(p));
    }
    const float getForca() const{
        return forca;
    }
    void agir(){
        operator++();
        Secres.percorrer();
    }
    const int getNumSecresVivos() const{
        return Secres.getTamanho();
    }
};

class Inteligencia{
private:
    Espiao espia1, espia2;
    const int max;
    void criarSecretos(){
        for(int i = 0; i < max; i++){
            Secreto* pS = new Secreto((float)i + 1);
            if(pS == nullptr){
                cerr << "Erro ao criar secreto" << endl;
                return;
            }
            if(i < max/2)
                espia1.incluirSecreto(pS);
            else
                espia2.incluirSecreto(pS);
        }
    }
    void executar(){
        int neutE1 = 0, neutE2 = 0;
        neutE1 = espia1.getNumSecresVivos();
        neutE2 = espia2.getNumSecresVivos();
        espia1.agir();
        espia2.agir();
        neutE1 -= espia1.getNumSecresVivos();
        neutE2 -= espia2.getNumSecresVivos();

        cout << "Espiã 1 neutralizou " << neutE1 << " agentes secretos" << endl;
        cout << "Espiã 2 neutralizou " << neutE2 << " agentes secretos" << endl;
    }
public:
    Inteligencia() : espia1(), espia2(), max(20){
        criarSecretos();

        executar();
    }
    ~Inteligencia(){}
};


}

using namespace agentes;

int main(){
    Inteligencia intel;
    return 0;
}
