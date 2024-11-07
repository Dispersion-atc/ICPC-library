// 内部では 1-based index で管理している点に注意
// 関数引数は 0-based index で ok
struct BIT2D {
  ll h, w;
  vector<vector<ll>> data;
  
  BIT2D() = default;
  BIT2D(ll h, ll w) : h(h), w(w), data(h + 1 , vector<ll>(w + 1, 0)) { }
  
  // a_x += val;
  void add(ll x, ll y, ll val) {
    x++, y++;
    for (ll i = x; i <= h; i += i & -i) {
      for (ll j = y; j <= w; j += j & -j) {
        data[i][j] += val;
      }
    }
    return;
  }
  
  // sum of a[0, x)[0, y)
  ll sum(ll x, ll y) {
    ll ret = 0;
    for (ll i = x; i > 0; i -= i & -i) {
      for (ll j = y; j > 0; j -= j & -j) {
        ret += data[i][j];
      }
    }
    return ret;
  }
  
  // sum of a[lx, rx)[ly, ry)
  ll sum(ll lx, ll ly, ll rx, ll ry) {
    return sum(rx, ry) - sum(lx, ry) - sum(rx, ly) + sum(lx, ly);
  }
  
};
