#include "../../merge_src_docs/template/24_template.hpp"
#include "../../merge_src_docs/graph/SCC.hpp"

// https://onlinejudge.u-aizu.ac.jp/services/ice/?problemId=GRL_3_C
void solve1() {
  ll N, M; cin >> N >> M;
  vector<pair<int, int>> edges(M);
  rep(i, M) {
    ll u, v; cin >> u >> v;
    edges[i] = {u, v};
  }
  SCC scc(N, edges);
  
  ll Q; cin >> Q;
  while(Q--) {
    ll u, v; cin >> u >> v;
    cout << (scc.cmp[u] == scc.cmp[v]) << '\n';
  }
  
  return;
}

int main() {
  solve1();
  
  return 0;
}
