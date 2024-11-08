#include "../../src2/others/template.hpp"
#include "../../src2/graph/PrimalDual.hpp"

// https://onlinejudge.u-aizu.ac.jp/services/ice/?problemId=GRL_6_B
void solve1() {
  ll V, E, F; cin >> V >> E >> F;
  PrimalDual<ll, ll> mcf(V);
  rep(i, E) {
    ll u, v, c, d; cin >> u >> v >> c >> d;
    mcf.add_edge(u, v, c, d);
  }
  cout << mcf.min_cost_flow(0, V-1, F) << endl;
  
  return;
}

int main() {
  solve1();
  
  return 0;
}
