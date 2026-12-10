#include <bits/stdc++.h>
using namespace std;
using ll = long long;

vector<vector<ll> > a;
vector<ll> mt;
vector<bool> used;

bool tyan(ll v) {
    if (used[v]) {
        return false;
    }
    used[v] = true;
    for (auto i : a[v]) {
        if (mt[i] == -1) {
            mt[i] = v;
            return true;
        }
    }


    for (auto i : a[v]) {
        if (tyan(mt[i])) {
            mt[i] = v;
            return true;
        }
    }
    return false;
}

int main() {
    ll n, m;
    cin >> n >> m;
    a.resize(n + 1);
    mt.resize(n + 1, -1);
    used.resize(n + 1, false);
    ll cnt = 0;
    for (int i = 0; i < m; i++) {
        ll v, u;
        cin >> v >> u;
        a[v].push_back(u);
    }


    for (int i = 1; i <= n; i++) {
        used.assign(n + 1, false);
        if (tyan(i)) {
            cnt++;
        }
    }

    cout << n - cnt;
}
