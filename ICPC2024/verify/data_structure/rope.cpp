#include "../../merge_src_docs/template/24_template.hpp"
#include "../../merge_src_docs/data_structure/rope.hpp"

// https://atcoder.jp/contests/typical90/tasks/typical90_ar
void solve1() {
  ll N, Q; cin >> N >> Q;
  rope< ll > rop;
  rep(i, N) {
    ll a; cin >> a;
    rop.push_back(a);
  }
  
  while(Q--) {
    ll t, x, y; cin >> t >> x >> y;
    x--, y--;
    if(t == 1) {
      ll a = rop[x], b = rop[y];
      rop.replace(x, b);
      rop.replace(y, a);
    }
    else if(t == 2) {
      ll b = rop.back();
      rop.pop_back();
      rop.insert(0, b);
    }
    else if(t == 3) {
      cout << rop[x] << '\n';
    }
  }
  
  return;
}


int main() {
  solve1();
  
  return 0;
}
