#include "../../merge_src_docs/template/24_template.hpp"
#include "../../merge_src_docs/tree/DoublingLCA.hpp"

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

// https://atcoder.jp/contests/abc014/tasks/abc014_4
void solve2() {
  int N; cin >> N;
  vector graph(N, vector<int>());
  rep(i, N-1) {
    ll x, y; cin >> x >> y;
    x--, y--;
    graph[x].emplace_back(y);
    graph[y].emplace_back(x);
  }
  
  LCA lca(N, graph, 0);
  
  ll Q; cin >> Q;
  while(Q--) {
    ll u, v; cin >> u >> v;
    u--, v--;
    cout << lca.dist(u, v) + 1 << '\n';
  }
  
  return;
}

int main() {
  // solve1();
  solve2();
  
  return 0;
}