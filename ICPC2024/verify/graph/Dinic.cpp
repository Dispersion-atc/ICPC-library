#include "../../src2/others/template.hpp"
#include "../../src2/graph/Dinic.hpp"

void solve() {
  ll N, M; cin >> N >> M;
  Dinic mf(N);
  rep(i, M) {
    ll u, v, c; cin >> u >> v >> c;
    mf.add_edge(u, v, c);
  }
  cout << mf.flow(0, N-1) << endl;
  
  return;
}

int main() {
  solve();
  
  return 0;
}