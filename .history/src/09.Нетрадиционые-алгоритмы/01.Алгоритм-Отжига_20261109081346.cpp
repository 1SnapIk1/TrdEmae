#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using dll = long double;
mt19937 rnd(179);
const ll maxr = 1e9+123;

dll get_rand(){
    return (rnd()%maxr)/maxr;
}

int main(){
    //ввод
    vector <ll> val;;


    ll best = 0;
    dll temp=1;
    dll cooling = 0.99;

    for (int i=0;i<100000;i++){
        temp*=cooling;
        vector <ll> temp = val;
        random_shuffle(temp.begin(),temp.end()); // переход в след состояние
        
        dll cnt = f(temp); 

        if (cnt>best || get_rand()<exp(-(cnt-best)/temp)){
            val = temp;
            best = cnt;
        }
    }
}