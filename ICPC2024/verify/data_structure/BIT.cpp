#include "../../src2/template/template.hpp"
#include "../../src2/data_structure/BIT.hpp"

// https://atcoder.jp/contests/arc033/tasks/arc033_3
void solve1() {
  ll Q; cin >> Q;
  const ll xmax = 2e5;
  BIT fw(xmax + 1);
  while (Q--) {
    ll t, x; cin >> t >> x;
    if (t == 1) {
      fw.add(x, 1);
    }
    else {
      x--;
      ll id = fw.max_right(x);
      cout << id << '\n';
      fw.add(id, -1);
    }
  }
  
  return;
}

// https://judge.yosupo.jp/problem/point_add_range_sum
void solve2() {
  ll N, Q; cin >> N >> Q;
  BIT fw(N);
  rep(i, N) {
    ll a; cin >> a;
    fw.add(i, a);
  }
  
  while(Q--) {
    ll t; cin >> t;
    if(t == 0) {
      ll p, x; cin >> p >> x;
      fw.add(p, x);
    }
    else {
      ll l, r; cin >> l >> r;
      cout << fw.sum(l, r) << '\n';
    }
  }
  
  return;
}

int main() {
  // solve1();
  solve2();
  
  return 0;
}