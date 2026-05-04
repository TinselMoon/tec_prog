#pragma once
#include <iostream>
using namespace std;

class String{
private:
    char* str;
    int tam;
public:
    String(const char* s = "");
    String(String &p);
    ~String();
    void setString(const char* s);
    void operator=(const char* s);
    void operator=(String &p);
    bool operator==(String &A);
    const char* getString() const;
    int size();
};

ostream& operator<<(ostream& saida, const String &s);
