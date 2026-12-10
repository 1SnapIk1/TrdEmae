// Простая O(n^2)-свёртка (замените на NTT при больших n)
std::vector<long long> Stirling2_row_conv(int n, int K,
                                          const std::vector<long long>& invfact) {
    // f[i] = (-1)^i * invfact[i]
    std::vector<long long> f(K + 1), g(K + 1);
    for (int i = 0; i <= K; ++i) {
        f[i] = (i & 1) ? (MOD - invfact[i]) % MOD : invfact[i];
        g[i] = modpow(i, n, MOD) * invfact[i] % MOD;
    }

    std::vector<long long> res(K + 1, 0);
    for (int k = 0; k <= K; ++k)
        for (int i = 0; i <= k; ++i)
            res[k] = (res[k] + f[i] * g[k - i]) % MOD;
    return res;
}