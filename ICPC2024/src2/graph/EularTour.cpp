pair<vi, vi> EularTour(vvi& g) {
  int n = g.size();
  vi L(n), R(n);
  auto dfs = [&](auto dfs, int v, int p, int& t) -> void {
    L[v] = t++;
    for (auto u : g[v]) {
      if (p != u) {
        dfs(dfs, u, v, t);
      }
    }
    R[v] = t;
  };
  int t = 0;
  dfs(dfs, 0, -1, t);
  return {L, R};
}