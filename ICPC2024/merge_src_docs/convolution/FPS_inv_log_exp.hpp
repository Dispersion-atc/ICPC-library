// switch src2/FPS/NTT.cpp or naive multiple
vll mul(vll f, vll g) { return convolution(f, g); }

// fの逆元を求める.
vll inv(vll f) {
  int n = f.size();
  vll invf = {modpow(f[0], mod - 2)};
  for (int k = 1; k < n; k <<= 1) {
    vll p(k * 2, 0), q(k * 2, 0);
    rep(i, min(n, k * 2)) p[i] = f[i];
    rep(i, k) q[i] = invf[i];
    p = mul(p, q);
    p.resize(2 * k);
    rep(i, k) {
      p[i] = 0;
      p[i + k] *= -1;
    }
    p = mul(p, q);
    p.resize(2 * k);
    rep(i, k) p[i] = invf[i];
    swap(invf, p);
  }
  invf.resize(n);
  for (auto &a : invf)
    if (a < 0) a += mod;
  return invf;
}

// fのlogを求める.
// 定数項が1でない場合はずらしておく
vll log(vll f) {
  int n = f.size();
  vll invf = inv(f);
  rep(i, n - 1) f[i] = ((i + 1) * f[i + 1]) % mod;
  f[n - 1] = 0;
  vll logf = mul(f, invf);
  for (int i = n - 1; i > 0; i--)
    logf[i] = (logf[i - 1] * modpow(i, mod - 2)) % mod;
  logf[0] = 0;
  return logf;
}

vll exp(vll f) {
  int n = f.size();
  vll expf = {1};
  for (int i = 1; i < n; i <<= 1) {
    expf.resize(i << 1);
    vll lg = log(expf);
    vll p = f;
    p.resize(i << 1);
    rep(j, (i << 1)) { p[j] -= lg[j]; }
    p[0] += 1;
    expf = mul(expf, p);
  }
  expf.resize(n);
  return expf;
}
