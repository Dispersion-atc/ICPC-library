#include "../../src2/template/template.hpp"
#include "../../src2/graph/PrimalDual.hpp"

// https://onlinejudge.u-aizu.ac.jp/services/ice/?problemId=GRL_6_B
void solve1() {
  ll V, E, F; cin >> V >> E >> F;
  PrimalDual<ll, ll> mcf(V);
  rep(i, E) {
    ll u, v, c, d; cin >> u >> v >> c >> d;
    mcf.add_edge(u, v, c, d);
  }
  auto [f, c] = mcf.min_cost_flow(0, V-1, F);
  if(f < F) c = -1;
  cout << c << endl;
  
  return;
}

// https://atcoder.jp/contests/practice2/tasks/practice2_e
void solve2() {
  ll N, K; cin >> N >> K;
  vector A(N, vector<ll>(N));
  rep(i, N) rep(j, N) cin >> A[i][j];
  
  ll S = N + N, T = S + 1;
  PrimalDual<ll, ll> mcf(T + 1);
  ll sum = 0;
  const ll INF = 1e10;
  rep(i, N) rep(j, N) {
    ll a = A[i][j];
    sum += a;
    mcf.add_edge(i, N + j, 1, INF - a);
  }
  rep(i, N) {
    mcf.add_edge(S, i, K, 0);
    mcf.add_edge(N + i, T, K, 0);
  }
  
  ll res = 0, tot = 0;
  vector B(N, vector<ll>(N, 0));
  rep(i, N * N) {
    auto [f, c] = mcf.min_cost_flow(S, T, 1);
    if (f == 0) break;
    tot += (INF - c);
    if (chmax(res, tot)) {
      for (auto e : mcf.edges()) {
        if (e.from == S || e.to == T) continue;
        ll u = e.from, v = e.to - N;
        B[u][v] = e.flow;
      }
    }
  }
  
  cout << res << '\n';
  rep(i, N) {
    rep(j, N) cout << (B[i][j] ? 'X' : '.');
    cout << '\n';
  }
  
  return;
}


int main() {
  solve1();
  // solve2();
  
  return 0;
}
