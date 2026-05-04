#include <string>
#include <iostream>
#include <vector>

#include <stdlib.h>
#include <time.h>
using namespace std;

void semente() // funcao suplementar para facilitar usar / testar o código.
{
    rand();
    time_t t;                   // https://pt.wikipedia.org/wiki/Time_t
    srand((unsigned) time(&t)); // Para função srand e rand vide: https://www.tutorialspoint.com/c_standard_library/c_function_srand.htm
    rand();
}

class Partido{
private:
    int votos;
    string nome;
public:
    Partido(string n = "") : nome(n), votos(0) {}
    ~Partido() {votos = 0; nome = "";}

    void operator++() {votos++;}
    const bool operator>(Partido &p){
        if(votos > p.votos){
            return true;
        }
        return false;
    }
    void setNome(const string n) {nome = n;}
    const string getNome() const {return nome;}
};

class SE;

class Urna{
protected:
    int id;
    int percentual;
    static SE* pS;
public:
    Urna() : id((rand() % 19) + 1), percentual(50) {}
    virtual ~Urna() {id = 0; percentual = 0; };
    virtual void votar();
    virtual const int getConfiavel() = 0;
    const int getId() const {return id;}
    static void setSE(SE* p) {pS = p;}
};

SE* Urna::pS = nullptr;


class Manual : public Urna{
private:
    int confiavel;
public:
    Manual() : Urna(), confiavel((rand() % 100) + 1) {}
    ~Manual() {};
    void votar() {
        if(pS == nullptr){
            cerr << "Erro, Sistema eleitoral não iniciado!" << endl;
            return;
        }
        percentual = confiavel/2; Urna::votar();}
    const int getConfiavel(){return confiavel;}
};

class Eletronica : public Urna{
private:
    const int confiavel;
public:
    Eletronica() : Urna(), confiavel(100) {}
    ~Eletronica() {};
    static vector<Urna*>* pV;

    void votar() {
        if(pS == nullptr){
            cerr << "Erro, Sistema eleitoral não iniciado!" << endl;
            return;
        }
        Urna::votar();
    }

    void informar_repetidas() {
        if(pV){
            for(int i = 0; i < 5; i++){
                Urna *p = pV->operator[](i);
                if(p){
                    if(p->getId() == id){
                        cout << "A urna manual de ID " << p->getId() << " eh repetida" << endl;
                    }
                }
                else{
                    cerr << "Erro, ponteiro de urna nulo" << endl;
                }
            }
        }
    }
    const int getConfiavel(){return confiavel;}
};
class SE{
private:
    const short int num_manual;
    const short int num_eletronica;
    vector<Urna*>urnas;
    Partido* partidos;
    void criarManuais();
    void criarEletronicas();
public:
    SE(Partido* ps = nullptr);
    ~SE();
    Partido* getPartido(int i) const {return (partidos+i);}
    void executar();


};

SE::SE(Partido* ps) : num_manual(5), num_eletronica(10), urnas(), partidos(ps)
{
    urnas.clear();
    criarManuais();
    criarEletronicas();
    Eletronica::pV = &urnas;
}

void SE::criarManuais(){
    Manual *p = nullptr;
    for(int i = 0; i < num_manual; i++){
        p = new Manual();
        if(p) urnas.push_back(static_cast<Urna*>(p));
        else cerr << "Erro ao criar urna Manual" << endl;
        p = nullptr;
    }
}

void SE::criarEletronicas(){
    Eletronica *p = nullptr;
    for(int i = 0; i < num_eletronica; i++){
        p = new Eletronica();
        if(p) urnas.push_back(static_cast<Urna*>(p));
        else cerr << "Erro ao criar urna Eletronica" << endl;
        p = nullptr;
    }
}

void SE::executar(){
    int tam = (int)urnas.size();
    for(int i = 0; i < tam; i++){
        if(urnas[i]){
            if(urnas[i]->getConfiavel() >= 70){
                urnas[i]->votar();
            }
        }
    }
}

SE::~SE(){
    int tam = (int)urnas.size();
    for(int i = 0; i < tam; i++){
        if(urnas[i]) delete urnas[i];
        urnas[i] = nullptr;
    }
    urnas.clear();
    Eletronica::pV = nullptr;
    partidos = nullptr;
}

vector<Urna*>* Eletronica::pV = nullptr;

void Urna::votar(){
    if(pS){
        Partido *p = nullptr;
        if(rand() % 101 <= percentual){
            p = pS->getPartido(0);
        }
        else{
            p = pS->getPartido(1);
        }
        if(p)
            p->operator++();
        else
            cerr << "Erro de ponteiro" << endl;
    }
}

int main()
{
    semente();

    Partido P[2];

    P[0].setNome("ZERO");
    P[1].setNome("UM");

    SE sistema(P);

    Urna::setSE(&sistema);

    sistema.executar();

    cout << "O partido vencedor é: ";
    if (P[0] > P[1])
    {
        cout << P[0].getNome() << endl;
    }
    else
    {
        cout << P[1].getNome() << endl;
    }

    cout << endl;
    cout << "FIM" << endl;

    return 0;
}
