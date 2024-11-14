#include "../../src2/others/template.hpp"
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

int main() {
  solve1();
  
  return 0;
}