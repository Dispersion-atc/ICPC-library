/*
Miller–Rabin素数判定法
*/
using i128=__int128_t;
i128 pow_mod_128(i128 A, i128 N, i128 M) {
    i128 res = 1 % M;
    A %= M;
    while (N>0) {
        if (N%2==1) res = (res * A) % M;
        A = (A * A) % M;
        N/=2;
    }
    return res;
}
bool is_prime(ll N) {
    if (N <= 1) return 0;
    if (N == 2) return 1;
    if (N % 2 == 0) return 0;
    vector<long long> A = {2,325,9375,28178,450775,9780504,1795265022};
    long long s = 0, d = N - 1;
    while (d % 2 == 0) {
        s++;
        d/=2;
    }
    for (auto a : A) {
        if (a % N == 0) return 1;
        long long t, x = pow_mod_128(a, d, N);
        if (x != 1) {
            for (t = 0; t < s; ++t) {
                if (x == N - 1) break;
                x = (i128(x) * x) % N;
            }
            if (t == s) return 0;
        }
    }
    return 1;
}
