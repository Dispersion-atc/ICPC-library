/*
- `len` を指定したうえで `precalc()` でテーブルを前計算．`len <= mod` である必要がある
- `binom(n, k)` は `n < len` を満たす必要がある
- `mod` が固定のときは `const ll mod = 998244353;` のようにする
- `a < len` に対して $O(1)$ で逆元が求められる．
*/

ll mod;

// 注意： % m を % mod と書かないように！
ll modpow(ll x, ll k, ll m = mod) {
  ll v = 1;
  while(k) {
    if(k & 1) v = v * x % m;
    x = x * x % m;
    k >>= 1;
  }
  return v;
}

int len;
vll fac, finv;

void precalc(ll m = mod) {
  fac.assign(len, 1), finv.assign(len, 1);
  rep2(i, 2, len) fac[i] = fac[i - 1] * i % m;
  finv[len - 1] = modpow(fac[len - 1], m - 2, m);
  for(int i = len - 2; i >= 0; i--) finv[i] = finv[i + 1] * (i + 1) % m;
}

ll binom(ll n, ll k, ll m = mod) {
  if(n < 0 || k < 0 || k > n) return 0;
  // assert(n < len);
  return fac[n] * finv[k] % m * finv[n - k] % m;
}

ll inv(ll a, ll m = mod) {
  // a = (a % m + m) % m; // 必要なら
  if(a < len) return fac[a - 1] * finv[a] % m;
  return modpow(a, m - 2, m);
}