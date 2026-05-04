#pragma once

namespace MinhasFuncs{

template<class TIPO>
class Lista{
private:

    class Elem{
    private:
        Elem* next;
        Elem* prev;
        TIPO* pElem;
    public:
        Elem() : next(nullptr), prev(nullptr), pElem(nullptr) {}
        ~Elem(){next = nullptr; prev = nullptr; pElem = nullptr;}

        void setNext(Elem* pNext){next = pNext;}
        void setPrev(Elem* pPrev){prev = pPrev;}
        void setElem(TIPO* pToElem){pElem = pToElem;}

        Elem* getNext(){return next;}
        Elem* getPrev(){return prev;}

        TIPO* getElem(){return pElem;}
    };

    Elem* First;
    Elem* Last;

public:

    Lista();
    ~Lista();

    void insert(TIPO* p);
    TIPO* operator[](int i);

};

template<class TIPO>
Lista<TIPO>::Lista(){
    First = nullptr;
    Last = nullptr;
}

template<class TIPO>
Lista<TIPO>::~Lista(){
    //Fazer loop para delete
    Last = nullptr;
    //Limpar nodes
    Elem *t;
    while(First != nullptr){
        t = First;
        First = First->getNext();
        delete t;
    }
    t = nullptr;
}

template<class TIPO>
void Lista<TIPO>::insert(TIPO* p){
    Elem* paux = nullptr;
    paux = new Elem;
    paux->setElem(p);
    if(First == nullptr){
        First = paux;
        Last = paux;
        return;
    }
    paux->setNext(First);
    First->setPrev(paux);
    First = paux;
}

template<class TIPO>
TIPO* Lista<TIPO>::operator[](int i){
    Elem* paux = First;
    for(int j = 0; j < i; j++){
        paux = paux->getNext();
    }
    return paux->getElem();
}
}
