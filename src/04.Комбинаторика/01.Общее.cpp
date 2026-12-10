const int m = 1e9 + 7;
int deg(int a, int n = m - 2) {
    int res = 1;
    while (n) {
        if (n % 2) { n--; res = res * a % m; }
        else { n >>= 1; a = a * a % m; }
    }
    return res;
}
int fact[MAXN];
void precalc() {
    fact[0] = 1;
    for (int i = 1; i < MAXN; i++) {
        fact[i] = fact[i - 1] * i % m;
    }
}
int C(int n, int k) {
    return fact[n] * deg(fact[k]) % m * deg(fact[n - k]) % m;
}
int A(int n, int k) {
    return fact[n] * deg(fact[n - k]) % m;
}
