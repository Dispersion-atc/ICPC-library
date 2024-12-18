ll mod_log(ll a, ll b, ll m) {
  // a^k ≡ b (mod m) を満たす最小の k を求める．存在しなければ -1
  a %= m;
  b %= m;
  ll f, g, r = 1 % m;
  if (!is_prime(m)) {
    for (f = 0; (g = __gcd(a, m)) > 1; ++f) {
      if (b % g) return (r == b) ? f : -1;
      b /= g;
      m /= g;
      (r *= (a / g)) %= m;
    }
    if (m == 1) return f;
  }
  ll inv = inv_mod(r, m), k = 0, ak = 1;
  b = b * inv % m;
  unordered_map<ll, ll> baby;
  for (; k * k < m; ++k) {
    if (baby.find(ak) == baby.end()) baby[ak] = k;
    ak = ak * a % m;
  }
  ll iak = inv_mod(ak, m);
  rep(i, k) {
    if (baby.find(b) != baby.end()) return f + i * k + baby[b];
    b = b * iak % m;
  }
  return -1;
}

ll mod_log_prime(ll a, ll b, ll m) {
  // m が素数の場合．実装が楽
  a %= m;
  b %= m;
  if (b == 1) return 0;
  if (a == 0) {
    if (b == 0) return 1;
    return -1;
  }
  int sq = 1;
  while (sq * sq <= m) sq++;
  unordered_map<ll, ll> baby;
  ll c = 1;
  baby[1] = 0;
  rep(i, sq) {
    c = c * a % m;
    if (c == b) return i + 1;
    if (baby.find(c) == baby.end()) baby[c] = i + 1;
  }
  ll r = modpow(c, m - 2, m);
  rep2(i, 1, sq + 1) {
    b = b * r % m;
    if (baby.find(b) != baby.end()) {
      return baby[b] + i * sq;
    }
  }
  return -1;
}