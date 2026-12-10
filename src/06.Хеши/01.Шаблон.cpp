const int cnt_primes = 2;
const int mod = 1e9 + 7;
const int primes[4] {
    53, 193, 1543, 1572869
};

struct Hashing {
    struct Node {
        int a[4];
        bool operator==(Node b) {
            for (int i=0;i<cnt_primes;i++) {
                if (b.a[i]!=a[i]) {
                    return false;
                }
            }
            return true;
        }
    };

    vector<vector<int>> h;
    vector<vector<int>> p;
    int n;

    void init(const string& s) {
        n = s.size();
        h.resize(cnt_primes, vector<int>(n + 1));
        p.resize(cnt_primes, vector<int>(n + 1, 1));

        for (int i = 0; i < n; ++i) {
            for (int j = 0; j < cnt_primes; ++j) {
                p[j][i + 1] = p[j][i] * 1ll * primes[j] % mod;
                h[j][i + 1] = (h[j][i] * 1ll * primes[j] % mod + s[i]) % mod;
            }
        }
    }

    Node get(int l, int r) {// [l; r)
        Node res;
        for (int i = 0; i < cnt_primes; ++i) {
            res.a[i] = (h[i][r] - h[i][l] * 1ll * p[i][r - l] % mod + mod) % mod;
        }
        return res;
    }
};
