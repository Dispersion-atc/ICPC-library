#include "../../merge_src_docs/template/24_template.hpp"
#include "../../merge_src_docs/math/crt.hpp"

// https://yukicoder.me/problems/447
void solve1() {
  vector<ll> X(3), Y(3);
  rep(i, 3) {
    ll x, y; cin >> x >> y;
    X[i] = x, Y[i] = y;
  }
  
  auto [r, m] = crt(X, Y);
  if(r == 0) r = m;
  cout << r << '\n';
  
  return;
}

int main() {
  solve1();
  
  return 0;
}