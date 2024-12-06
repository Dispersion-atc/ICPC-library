#include "../../src2/template/template.hpp"
#include "../../src2/graph/PrimalDual.hpp"
#include "../../src2/graph/Bflow.hpp"

#include "../../src2/graph/SCC.cpp"

// https://atcoder.jp/contests/abc214/tasks/abc214_h
void solve1() {
  int N, M, K; cin >> N >> M >> K;
  vector<pair<int, int>> edges(M);
  rep(i, M) {
    int a, b; cin >> a >> b;
    a--, b--;
    edges[i] = {a, b};
  }
  vector<ll> X(N);
  for(auto &x : X) cin >> x;
  
  SCC scc(N, edges);
  
  ll sn = scc.group.size();
  vector<ll> sx(sn, 0);
  rep(i, N) sx[scc.cmp[i]] += X[i];
  vector<pair<ll, ll>> se;
  for(auto [a, b] : edges) {
    ll sa = scc.cmp[a], sb = scc.cmp[b];
    if(sa != sb) se.push_back({sa, sb});
  }
  sort(all(se));
  se.erase(unique(all(se)), se.end());
  
  // print(sx);
  // print(scc.cmp);
  // for(auto [a, b] : se) print(a, b);
  
  ll U = 2 * sn, V = U + 1;
  Bflow<ll, ll, PrimalDual> bf(V + 1);
  
  bf.add_edge(U, 2 * scc.cmp[0], 0, K, 0);
  rep(i, sn) {
    ll v0 = 2 * i, v1 = v0 + 1;
    bf.add_edge(v1, V, 0, K, 0);
    bf.add_edge(v0, v1, 0, 1, -sx[i]);
    bf.add_edge(v0, v1, 0, K, 0);
  }
  for(auto [a, b] : se) {
    ll a1 = 2 * a + 1, b0 = 2 * b;
    bf.add_edge(a1, b0, 0, K, 0);
  }
  bf.add_flow(U, V, K);
  
  auto [b, c] = bf.calc_min_cost();
  cout << -c << endl;
  
  return;
}

// https://atcoder.jp/contests/abc231/tasks/abc231_h
void solve2() {
  ll H, W, N; cin >> H >> W >> N;
  // [0, H) - [H+0, H+W)
  ll S = H + W, T = S + 1;
  Bflow<ll, ll, PrimalDual> bf(T+1);
  rep(i, N) {
    ll a, b, c; cin >> a >> b >> c;
    a--, b--;
    bf.add_edge(a, H+b, 0, 1, c);
  }
  const ll Fmax = 2e3;
  rep(i, H) bf.add_edge(S, i, 1, Fmax, 0);
  rep(i, W) bf.add_edge(H+i, T, 1, Fmax, 0);
  bf.add_edge(T, S, 0, Fmax, 0);
  
  auto [B, C] = bf.calc_min_cost();
  // print(B, C);
  cout << C << endl;
  
  return;
}

int main() {
  // solve1();
  solve2();
  
  return 0;
}
