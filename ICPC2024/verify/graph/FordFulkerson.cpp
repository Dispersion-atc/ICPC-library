#include "../../src2/others/template.hpp"
#include "../../src2/graph/FordFulkerson.hpp"

// https://onlinejudge.u-aizu.ac.jp/services/ice/?problemId=GRL_6_A
void solve1() {
  ll V, E; cin >> V >> E;
  FordFulkerson<ll> mf(V);
  rep(i, E) {
    ll u, v, c; cin >> u >> v >> c;
    mf.add_edge(u, v, c);
  }
  cout << mf.flow(0, V-1) << endl;
  
  return;
}

int main() {
  solve1();
  
  return 0;
}