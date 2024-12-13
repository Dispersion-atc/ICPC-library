/*
- `gcd convolution` : 長さ N+1 の 0-indexed の列 $a,b$ に対して $c_k=(gcd(i,j)=k となる (i,j) の組すべてに対する a_ib_j の総和)$ で定まる列 $c$ 
- `lcm convolution` : gcd convolution の lcm ver.
- あらかじめ `vector<ll> primes` に $N$ 以下の素数を昇順に列挙しておく．
*/

vll seive, primes;
void gen_primes(int n) {
  seive.assign(n + 1, -1);
  rep2(p, 2, n + 1) {
    if(seive[p] == -1) {
      primes.push_back(p);
      for(int i = p; i <= n; i += p) { seive[i] = p; }
    }
  }
}

void multiple_zeta(vll &a) {
  // (0 1 2 3 4 5 6 7 8) -> (0 36 20 9 12 5 6 7 8)
  int n = a.size() - 1;
  for(auto p : primes) {
    if(p > n) break;
    for(ll i = n / p; i > 0; i--) {
      a[i] += a[i * p];
      a[i] %= mod;
    }
  }
}

void multiple_mobius(vll &a) {
  // (0 36 20 9 12 5 6 7 8) -> (0 1 2 3 4 5 6 7 8)
  int n = a.size() - 1;
  for(auto p : primes) {
    if(p > n) break;
    for(ll i = 1; i * p <= n; i++) {
      a[i] += mod - a[i * p];
      a[i] %= mod;
    }
  }
}

vll gcd_convolution(vll a, vll b) {
  int n = a.size();
  multiple_zeta(a);
  multiple_zeta(b);
  vll c(n);
  rep(i, n) c[i] = a[i] * b[i] % mod;
  multiple_mobius(c);
  return c;
}

void divisor_zeta(vll &a) {
  // (0 1 2 3 4 5 6 7 8) -> (0 1 3 4 7 6 12 8 15)
  int n = a.size() - 1;
  for(auto p : primes) {
    if(p > n) break;
    for(int i = 1; i * p <= n; i++) {
      a[i * p] += a[i];
      a[i * p] %= mod;
    }
  }
}

void divisor_mobius(vll &a) {
  // (0 1 3 4 7 6 12 8 15) -> (0 1 2 3 4 5 6 7 8)
  int n = a.size() - 1;
  for(auto p : primes) {
    if(p > n) break;
    for(int i = n / p; i > 0; i--) {
      a[i * p] += mod - a[i];
      a[i * p] %= mod;
    }
  }
}

vll lcm_convolution(vll a, vll b) {
  int n = a.size();
  divisor_zeta(a);
  divisor_zeta(b);
  vll c(n);
  rep(i, n) c[i] = a[i] * b[i] % mod;
  divisor_mobius(c);
  return c;
}