#include "../../src2/others/template.hpp"
#include "../../src2/graph/Dinic.hpp"

// https://onlinejudge.u-aizu.ac.jp/services/ice/?problemId=GRL_6_A
void solve1() {
  ll N, M; cin >> N >> M;
  Dinic mf(N);
  rep(i, M) {
    ll u, v, c; cin >> u >> v >> c;
    mf.add_edge(u, v, c);
  }
  cout << mf.flow(0, N-1) << endl;
  
  return;
}

// https://judge.yosupo.jp/problem/bipartitematching
void solve2() {
  ll L, R, M; cin >> L >> R >> M;
  vector< array<ll, 2> > edges(M);
  rep(i, M) {
    ll a, b; cin >> a >> b;
    edges[i] = {a, b};
  }
  
  mt19937 engine(42);
  shuffle(all(edges), engine);
  ll S = L + R, T = S + 1;
  Dinic<ll> mf(T + 1);
  rep(i, L) mf.add_edge(S, i, 1);
  rep(i, R) mf.add_edge(L + i, T, 1);
  rep(i, M) mf.add_edge(edges[i][0], L + edges[i][1], 1);
  
  ll K = mf.flow(S, T);
  cout << K << '\n';
  for (auto e : mf.edges()) {
    if (e.from == S || e.to == T) continue;
    ll u = e.from, v = e.to - L;
    if (e.flow == 1) cout << u << ' ' << v << '\n';
  }
  
  return;
}

int main() {
  // solve1();
  solve2();
  
  return 0;
}