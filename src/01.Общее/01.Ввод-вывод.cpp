#include<bits/stdc++.h>
const ld pi = acos(-1);

template<typename T1, typename T2>
ostream &operator<<(ostream &os, const pair<T1, T2> &p) {
    return os << p.first << ' ' << p.second << endl;
}

template<typename T1, typename T2>
istream &operator>>(istream &is, pair<T1, T2> &p) {
    return is >> p.first >> p.second;
}

template<typename T>
ostream &operator<<(ostream &os, const vector<T> &vec) {
    for (size_t i = 0; i < vec.size(); i++)
        os << vec[i] << " \n"[i + 1 == vec.size()];
    return os;
}

template<typename T>
istream &operator>>(istream &is, vector<T> &vec) {
    for (T &it : vec) is >> it;
    return is;  
}
#ifdef LOCAL
    #define dbg(x) cout << #x << ": " << (x) << endl;
#else
    #define dbg(x)
#endif
signed main() {
    #ifdef LOCAL
        freopen("in", "r", stdin);
    #else
        ios_base::sync_with_stdio(false);
        cin.tie(0);
        cout.tie(0);
    #endif
}
