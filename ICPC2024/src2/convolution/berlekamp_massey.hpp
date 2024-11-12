vll berlekamp_massey(vll A) {
  int n = A.size();
  vll B = {1}, C = {1};
  int l = 0, m = 1, p = 1;
  rep(i, n) {
    ll d = A[i];
    rep2(j, 1, l + 1) {
      d += C[j] * A[i - j];
      d %= mod;
    }
    if (d == 0) {
      m++;
      continue;
    }
    vll T = C;
    ll q = modpow(p, mod - 2) * d % mod;
    while (C.size() < B.size() + m) {
      C.push_back(0);
    }
    rep(j, B.size()) {
      C[j + m] -= q * B[j];
      C[j + m] %= mod;
    }
    if (2 * l <= i) {
      B = T;
      l = i + 1 - l;
      m = 1;
      p = d;
    } else {
      m++;
    }
  }
  vll res;
  rep2(i, 1, C.size()) { res.push_back((-C[i] % mod + mod) % mod); }
  return res;
}