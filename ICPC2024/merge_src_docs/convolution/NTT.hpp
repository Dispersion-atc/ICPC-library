// 注意: 計算結果は元の数列の長さの和-1を2冪に拡大しているため, for(auto
// )とかで出力すると非想定な0が出る恐れあり
const ll mod = 998244353;
const ll root = 3;

ll modpow(ll a, ll n) {
  a %= mod;
  if(n == 0) return 1;
  if(n % 2) return (a * modpow(a, n - 1)) % mod;
  ll t = modpow(a, n / 2);
  return (t * t) % mod;
}

void FFT(vll &A, bool rev = 0) {
  int n = A.size();
  vll LOOP;
  for(int m = n; m > 1; m >>= 1) LOOP.emplace_back(m);
  if(rev) reverse(LOOP.begin(), LOOP.end());
  for(int m : LOOP) {
    ll omega = modpow(root, (mod - 1) / m);
    if(rev) omega = modpow(omega, mod - 2);
    rep(s, n / m) {
      ll w = 1;
      rep(i, m / 2) {
        ll L = A[s * m + i];
        ll R = (A[s * m + i + m / 2] * (rev ? w : 1)) % mod;
        A[s * m + i] = (L + R) % mod;
        A[s * m + i + m / 2] = ((L - R + mod)) * (rev ? 1 : w) % mod;
        w = (w * omega) % mod;
      }
    }
  }
};

vll convolution(vll &A, vll &B) {
  int siz = A.size() + B.size() - 1;
  int n = 1;
  while(n < siz) n <<= 1;
  vll NA(A.begin(), A.end()), NB(B.begin(), B.end());
  NA.resize(n);
  NB.resize(n);
  FFT(NA);
  FFT(NB);
  rep(i, n) NA[i] = (NA[i] * NB[i]) % mod;
  FFT(NA, 1);
  ll invn = modpow(n, mod - 2);
  rep(i, n) NA[i] = (NA[i] * invn) % mod;
  return NA;
}
