/*
- 長さが等しい $2$ 冪の列 $a,b$ に対して． $c_k=\sum_{i\ op\ j = k}a[i]\times
b[j]$ として列 $c$ を求める．$op$ は `bitwise xor/or/and`
*/
constexpr ll mod = 998244353;

ll modpow(ll x, ll k) {
  ll res = 1;
  while(k) {
    if(k & 1) res = res * x % mod;
    x = x * x % mod;
    k >>= 1;
  }
  return res;
}

void hadamard(vll &a) {
  int n = a.size();
  for(int i = 1; i < n; i <<= 1) {
    rep(j, n) {
      if((j & i) == 0) {
        ll x = a[j], y = a[j | i];
        a[j] = (x + y) % mod, a[j | i] = (x - y + mod) % mod;
      }
    }
  }
}

vll xor_convolution(vll a, vll b) {
  int n = a.size();
  hadamard(a);
  hadamard(b);
  rep(i, n) a[i] = (a[i] * b[i]) % mod;
  hadamard(a);
  ll inv = modpow(n, mod - 2);
  rep(i, n) a[i] = (a[i] * inv) % mod;
  return a;
}

void subset_zeta(vll &a) {
  // [1, 2, 3, 4, 5, 6, 7, 8] -> [1, 3, 4, 10, 6, 14, 16, 36]
  int n = a.size();
  for(int i = 1; i < n; i <<= 1) {
    rep(j, n) {
      if((j & i) == 0) {
        a[j | i] += a[j];
        a[j | i] %= mod;
      }
    }
  }
}

void subset_mobius(vll &a) {
  // [1, 2, 3, 4, 5, 6, 7, 8] -> [1, 1, 2, 0, 4, 0, 0, 0]
  int n = a.size();
  for(int i = 1; i < n; i <<= 1) {
    rep(j, n) {
      if((j & i) == 0) {
        a[j | i] += mod - a[j];
        a[j | i] %= mod;
      }
    }
  }
}

vll or_convolution(vll a, vll b) {
  int n = a.size();
  subset_zeta(a);
  subset_zeta(b);
  vll c(n);
  rep(i, n) c[i] = (a[i] * b[i]) % mod;
  subset_mobius(c);
  return c;
}

void superset_zeta(vll &a) {
  // [7, 6, 5, 4, 3, 2, 1, 0] -> [28, 12, 10, 4, 6, 2, 1, 0]
  int n = a.size();
  for(int i = 1; i < n; i <<= 1) {
    rep(j, n) {
      if((j & i) == 0) {
        a[j] += a[j | i];
        a[j] %= mod;
      }
    }
  }
}

void superset_mobius(vll &a) {
  // [8, 7, 6, 5, 4, 3, 2, 1] -> [0, 0, 0, 4, 0, 2, 1, 1]
  int n = a.size();
  for(int i = 1; i < n; i <<= 1) {
    rep(j, n) {
      if((j & i) == 0) {
        a[j] += mod - a[j | i];
        a[j] %= mod;
      }
    }
  }
}

vll and_convolution(vll a, vll b) {
  int n = a.size();
  superset_zeta(a);
  superset_zeta(b);
  vll c(n);
  rep(i, n) c[i] = a[i] * b[i] % mod;
  superset_mobius(c);
  return c;
}