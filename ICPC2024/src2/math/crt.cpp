ll extgcd(ll a, ll b, ll &x, ll &y) {
  // assert(a >= 0 && b >= 0);
  if (!b) return x = 1, y = 0, a;
  ll d = extgcd(b, a % b, y, x);
  y -= a / b * x;
  return d;
}

ll inv_mod(ll x, ll m) {
  ll y, z;
  extgcd(x, m, y, z);
  return (y % m + m) % m;
}

pair<ll, ll> crt(vll r, vll m) {
  int n = r.size();
  ll r0 = 0, m0 = 1;
  rep(i, n) {
    ll g, im, x;
    g = extgcd(m0, m[i], im, x);
    if ((r[i] - r0) % g) return {-1, -1};
    ll tmp = (r[i] - r0) / g * im % (m[i] / g);
    r0 += m0 * tmp;
    m0 *= m[i] / g;
  }
  return {(r0 % m0 + m0) % m0, m0};
}