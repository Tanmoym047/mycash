#include <iostream>
#include <conio.h>
using namespace std;

string pass_gen()
{
    string p = "";
    char ch;
    ch = getch();
    while (ch != 13)
    {
        p.push_back(ch);
        cout << "*";
        ch = getch();
    }
    cout << endl;
    return p;
}

int main(){
    string pin = pass_gen();
    cout << pin << endl;
}