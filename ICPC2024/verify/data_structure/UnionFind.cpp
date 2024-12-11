#include "../../merge_src_docs/template/24_template.hpp"
#include "../../merge_src_docs/data_structure/UnionFind.hpp"

// https://atcoder.jp/contests/practice2/tasks/practice2_a
void solve1() {
  ll N, Q; cin >> N >> Q;
  dsu uf(N);
  while(Q--) {
    ll t, u, v; cin >> t >> u >> v;
    if(t == 0) {
      uf.merge(u, v);
    }
    else if(t == 1) {
      cout << uf.same(u, v) << '\n';
    }
  }
  
  return;
}

int main() {
  solve1();
  
  return 0;
}
