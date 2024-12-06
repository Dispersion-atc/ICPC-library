/*
- `len` を指定したうえで `precalc()` でテーブルを前計算．`len <= mod` である必要がある
- `binom(n, k)` は `n < len` を満たす必要がある
- `mod` が固定のときは `const ll mod = 998244353;` のようにする
- `a < len` に対して $O(1)$ で逆元が求められる．
*/

ll mod;

ll powll(ll x, ll k) {
  ll v = 1;
  while(k) {
    if(k & 1) v = v * x % mod;
    x = x * x % mod;
    k >>= 1;
  }
  return v;
}

int len;
vll fac, finv;

void precalc() {
  fac.assign(len, 1), finv.assign(len, 1);
  rep2(i, 2, len) fac[i] = fac[i - 1] * i % mod;
  finv[len - 1] = powll(fac[len - 1], mod - 2);
  for(int i = len - 2; i >= 0; i--) finv[i] = finv[i + 1] * (i + 1) % mod;
}

ll binom(ll n, ll k) {
  if(n < 0 || k < 0 || k > n) return 0;
  // assert(n < len);
  return fac[n] * finv[k] % mod * finv[n - k] % mod;
}

ll inv(ll a) {
  // a = (a % mod + mod) % mod; // 必要なら
  if(a < len) return fac[a - 1] * finv[a] % mod;
  return powll(a, mod - 2);
}