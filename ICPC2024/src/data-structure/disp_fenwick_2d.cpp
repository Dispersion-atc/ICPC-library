#include <bits/stdc++.h>
using namespace std;

using ll = long long;

/*--- fenwick_tree_2d ---*/

// 内部では 1-index で管理する点に注意
// 引数は 0-index で
struct fenwick_tree_2d {
  ll h, w;
  vector<vector<ll>> bit;

  fenwick_tree_2d() = default;
  fenwick_tree_2d(ll nh, ll nw) : h(nh + 1), w(nw + 1), bit(nh + 1, vector<ll>(nw + 1, 0)) {}

  // a_{idx, idy} += val
  void add(ll idx, ll idy, ll val) {
    idx++, idy++;
    for (ll x = idx; x <= h; x += x & -x) {
      for (ll y = idy; y <= w; y += y & -y) {
        bit[x][y] += val;
      }
    }
    return;
  }

  // sum of [{0, 0}, {idx, idy})
  ll sum(ll idx, ll idy) {
    ll ret = 0;
    for (ll x = idx; x > 0; x -= x & -x) {
      for (ll y = idy; y > 0; y -= y & -y) {
        ret += bit[x][y];
      }
    }
    return ret;
  }

  // sum of [{lx, ly}, {rx, ry})
  ll sum(ll lx, ll ly, ll rx, ll ry) {
    assert(lx <= rx && ly <= ry);
    return sum(rx, ry) - sum(lx, ry) - sum(rx, ly) + sum(lx, ly);
  }
};

/*--- main ---*/

// NOT tested

int main() {
  return 0;
}