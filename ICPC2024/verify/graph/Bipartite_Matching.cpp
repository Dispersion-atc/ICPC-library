#include "../../merge_src_docs/template/24_template.hpp"
#include "../../merge_src_docs/graph/Bipartite_Matching.hpp"

// https://onlinejudge.u-aizu.ac.jp/services/ice/?problemId=GRL_7_A
void solve1() {
  ll X, Y, E; cin >> X >> Y >> E;
  vector<pair<int, int>> edges(E);
  rep(i, E) {
    ll u, v; cin >> u >> v;
    edges[i] = {u, v};
  }
  
  vector<pair<int, int>> match = Bipartite_Matching(X, Y, edges);
  cout << match.size() << '\n';
  
  return;
}

int main() {
  solve1();
  
  return 0;
}
