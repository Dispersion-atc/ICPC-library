// `vi ans = maximum_independent_set(n, edges);`
// で最大独立集合を取得する．計算量 $3^{N/3}$ らしい．
using ull = unsigned ll;

vi maximum_independent_set(int n, vector<pair<int, int>> &edges) {
  vvi g(n, vi(n, 0));
  for(auto [u, v] : edges) g[u][v] = g[v][u] = 1;
  vector<ull> G(n);
  rep(i, n) rep(j, n) if(i != j && !g[i][j]) G[i] |= 1ULL << j;

  int MX = 0;
  ull bit = 0;
  auto calc = [&](auto calc, int R, ull P, ull X, ull V) -> void {
    if((P | X) == 0) {
      if(R > MX) MX = R, bit = V;
      return;
    }
    int u = __builtin_ctzll(P | X);
    ull c = P & ~G[u];
    while(c) {
      int v = __builtin_ctzll(c);
      calc(calc, R + 1, P & G[v], X & G[v], V | 1ULL << v);
      P ^= 1ULL << v;
      X |= 1ULL << v;
      c ^= 1ULL << v;
    }
  };

  calc(calc, 0, (1ULL << n) - 1, 0, 0);
  vi ans;
  rep(i, n) {
    if((bit >> i) & 1) ans.push_back(i);
  }
  return ans;
}