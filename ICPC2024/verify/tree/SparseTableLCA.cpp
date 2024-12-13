#include "../../merge_src_docs/template/24_template.hpp"
#include "../../merge_src_docs/tree/SparseTableLCA.hpp"

// https://onlinejudge.u-aizu.ac.jp/services/ice/?problemId=GRL_5_C
void solve1() {
  int N; cin >> N;
  vector graph(N, vector<int>());
  rep(i, N) {
    ll k; cin >> k;
    rep(j, k) {
      ll c; cin >> c;
      graph[i].emplace_back(c);
      graph[c].emplace_back(i);
    }
  }
  
  LCA lca(N, graph, 0);
  
  ll Q; cin >> Q;
  while(Q--) {
    ll u, v; cin >> u >> v;
    cout << lca.lca(u, v) << '\n';
  }
  
  return;
}

int main() {
  solve1();
  
  return 0;
}