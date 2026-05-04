#include <iostream>
#include <stdlib.h>
#include <time.h>
using namespace std;

class Academico{
protected:
    int id;
    static int cont_id;
private:
    virtual void executar() = 0; //definido
public:
    Academico(){} //definido
    virtual ~Academico() {} //definido

    virtual int getNota() {return -1;} //definida
    const int getId() const {return id;} //definida
};

int Academico::cont_id = 0;

class Discente : public Academico{
private:
    int nota;
    void executar() {operator--(); operator++();} //OK
    void operator--() {
        int random = (rand() % 100) + 1;
        if( random <= 30 && nota > 0){
            nota--;
        }
    } // OK
    void operator++(){
        int random = (rand() % 100) + 1;
        if(random >= 70 && nota < 100){
            nota++;
        }
    } //OK
public:
    Discente() : Academico(), nota(rand() % 100 + 1){ cont_id++; id = cont_id;} //OK
    ~Discente() {} //OK
    int getNota() {executar(); return nota;} //OK

};

class Turma{
private:
    class Nodo{
    public:
        Academico* pAcad;
        Nodo* pProx;
        bool dinamico;
        Nodo(Academico* pA = nullptr, const bool d = true){
            pAcad = pA;
            pProx = nullptr;
            dinamico = d;
        }//OK
    };

    Nodo* pPrim;

public:
    Turma() : pPrim(nullptr) {}
    ~Turma(){
        for(Nodo* pN = pPrim, *pNext = pN; pN != nullptr; pN = pNext){
            pNext = pN->pProx;
            if(pN->dinamico)
                delete pN->pAcad;
            delete pN;
        }
    }//OK
    void incluir(Academico* p, const bool d = true); //OK
    const float getMedia() const{
        int media = 0;
        for(Nodo* p = pPrim; p != nullptr; p = p->pProx){
            if(p->dinamico == true){
                Discente* pDisc = dynamic_cast<Discente*>(p->pAcad);
                if(pDisc){
                    int nota = pDisc->getNota();
                    if(nota >= 0){
                        media += nota;
                    }
                }
            }
        }
        return (float)media/10;

    } //OK
};

class Docente : public Academico{
private:
    Turma* pTur;
    void executar(){
        if(!pTur){
            cerr << "Ponteiro de turma nulo" << endl;
            return;
        }
        cout << "Media da Turma: " << pTur->getMedia() << endl;
    } //OK
public:
    Docente(Turma* pT = nullptr) : Academico(){
        pTur = pT;
        cont_id++;
        id = cont_id;
    } //OK
    ~Docente(){
        executar();
    } //OK
};


void Turma::incluir(Academico*p, const bool d){
    Nodo* pN = nullptr;
    pN = new Nodo(p, d);
    if(pN == nullptr){
        cerr << "Erro ao incluir academico" << endl;
        return;
    }
    pN->pProx = pPrim;
    pPrim = pN;
}

class Universidade{
private:
    Turma T1;
    Turma T2;
    Docente* pProf1;
    Docente* pProf2;

    void criarDocentes(); // OK
    void criarDiscentes(); //OK
    void executar();

public:
    Universidade();// OK
    ~Universidade(){executar();}// OK
};

Universidade::Universidade() : T1(), T2(), pProf1(nullptr), pProf2(nullptr){
    criarDocentes();
    criarDiscentes();
}

void Universidade::criarDocentes(){
    Docente *p1 = nullptr, *p2 = nullptr;
    p1 = new Docente(&T1);
    if(p1 == nullptr){
        cerr << "Erro ao criar docente" << endl;
        return;
    }
    pProf1 = p1;
    p2 = new Docente(&T2);
    if(p2 == nullptr){
        cerr << "Erro ao criar docente" << endl;
        return;
    }
    pProf2 = p2;
}

void Universidade::criarDiscentes(){
    Discente* pD = nullptr;
    for(int i = 0; i < 10; i++){
        pD = new Discente();
        if(pD == nullptr){
            cerr << "Erro ao alocar memoria para discente" << endl;
            return;
        }
        T1.incluir(static_cast<Academico*>(pD), true);
        pD = nullptr;
    }
    for(int i = 0; i < 10; i++){
        pD = new Discente();
        if(pD == nullptr){
            cerr << "Erro ao alocar memoria para discente" << endl;
            return;
        }
        T2.incluir(static_cast<Academico*>(pD), true);
        pD = nullptr;
    }
    T1.incluir(static_cast<Academico*>(pProf2), false);
}

void Universidade::executar(){
    delete pProf1;
    pProf1 = nullptr;
    delete pProf2;
    pProf2 = nullptr;
}

int main(){
    srand(time(nullptr));
    Universidade U;
    return 0;
}
