vector<pair<int, int>> General_Matching(int N, vector<pair<int, int>> edges) {
  mt19937 rnd;
  vi used(N + 1), mt(N + 1);
  vvi g(N + 1);
  for (auto [u, v] : edges) {
    if (u != v) {
      g[u + 1].push_back(v + 1);
      g[v + 1].push_back(u + 1);
    }
  }

  int T;

  auto dfs = [&](auto dfs, int v) -> bool {
    used[v] = T;
    shuffle(g[v].begin(), g[v].end(), rnd);
    for (auto u : g[v]) {
      int w = mt[u];
      if (used[w] < T) {
        mt[v] = u, mt[u] = v, mt[w] = 0;
        if (!w || dfs(dfs, w)) return true;
        mt[u] = w, mt[w] = u, mt[v] = 0;
      }
    }
    return false;
  };

  rep(i, 10) {
    used.assign(N + 1, 0);
    for (T = 1; T <= N; ++T) {
      if (!mt[T]) dfs(dfs, T);
    }
  }

  vector<pair<int, int>> P;
  rep(i, N) {
    if (mt[i + 1] > 0 && mt[i + 1] < i + 1) {
      P.push_back({mt[i + 1] - 1, i});
    }
  }
  return P;
}