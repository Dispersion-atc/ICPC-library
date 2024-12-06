// sum [i = 0, 1, ..., n - 1] floor((a*i+b)/m)
ll floor_sum(ll n, ll m, ll a, ll b) {
  ll ans = 0;
  while(true) {
    if(a >= m) {
      ans += n * (n - 1) / 2 * (a / m);
      a %= m;
    }
    if(b >= m) {
      ans += n * (b / m);
      b %= m;
    }
    ll y = a * n + b;
    if(y < m) break;
    n = y / m;
    b = y % m;
    swap(m, a);
  }
  return ans;
}