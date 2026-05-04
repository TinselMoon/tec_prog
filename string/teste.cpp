#include "mystring.h"
#include <iostream>
using namespace std;

int main(void){
    String s1 = "testando essa bosta";
    cout << s1.getString() << endl;
    s1 = "mudando um pouco a frase agora";
    String s2 = s1;
    cout << s1 << endl;
    cout << s2 << endl;
    if(s1 == s2){
        cout << "São IGUAIS" << endl;
    }
    return 0;
}
