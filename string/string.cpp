#include "string.h"
#include "mystring.h"

String::String(const char* s){
    str = NULL;
    tam = 0;
    setString(s);
}

String::String(String &p){
    str = NULL;
    tam = 0;
    setString(p.getString());
}

String::~String(){
    delete[] str;
    str = NULL;
    tam = 0;
}

void String::operator=(const char* s){
    setString(s);
}
void String::operator=(String &p){
    setString(p.getString());
}

bool String::operator==(String &A){
    if(strcmp(A.getString(), getString()) == 0){
        return true;
    }
    return false;
}

void String::setString(const char* s){
    if(str != NULL){
        delete[] str;
    }
    tam = strlen(s);
    str = new char[tam + 1];
    strcpy(str, s);
}

const char* String::getString() const{
    return str;
}

int String::size(){
    return tam;
}

ostream& operator<<(ostream& saida, const String &s){
    saida << s.getString();
    return saida;
}
