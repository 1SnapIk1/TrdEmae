#include "bits/stdc++.h"
using namespace std;
using ll = int;
using ss = string;

struct node{
    array<ll,26> nx;
    ll suf = -1; // суффиксная ссылка
    ll ssuf = -1; // сжатая суф ссылка
    ll term = 0; 
    ll cnt = 0;
    vector <ll> idx;
    node (){
        nx.fill(-1);
    }
};


vector <node> t(1);

void add(ss s,ll idx){
    ll v = 0;
    for (auto i:s){
        if (t[v].nx[i-'a']==-1){
            t.emplace_back();
            t[v].nx[i-'a']=t.size()-1;
        }
        v = t[v].nx[i-'a'];
    }
    t[v].idx.emplace_back(idx);
    t[v].term++;
}

vector <ll> w;

void build_aho(){
    deque<pair<int,int>> q;

    for (int i=0;i<26;i++){
        if (t[0].nx[i]==-1){
            t[0].nx[i]=0;
        }else{
            q.emplace_back(0,i);
        }
    }
    while (!q.empty()){
        auto [b,x]=q.front();
        w.emplace_back(t[b].nx[x]);
        q.pop_front();

        ll a = t[b].nx[x];
        ll c = t[b].suf;
        if (c==-1){
            t[a].suf=b;
        }else{
            t[a].suf = t[c].nx[x];
        }

        if (t[t[a].suf].term>0){
            t[a].ssuf=t[a].suf;
        }else{
            t[a].ssuf = t[t[a].suf].ssuf;
        };

        for (int i=0;i<26;i++){
            if (t[a].nx[i]==-1){
                t[a].nx[i]=t[t[a].suf].nx[i];
            }else{
                q.emplace_back(a,i);
            }
        }
    }
}
//O(nk),k-алфавит,n-длина