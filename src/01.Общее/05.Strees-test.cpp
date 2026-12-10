#include <bits/stdc++.h>
using namespace std;
using ll = long long;

int main() {
    while (true) {
        system("gencpp.exe > in.txt");
        system("main2.exe < in.txt > out2.txt");
        system("main.exe < in.txt > out.txt");
        if (!system("fc out.txt out2.txt")) {
            cout<<"OK";
        }else {
            cout<<"WA";
            return 0;
        }
    }
}