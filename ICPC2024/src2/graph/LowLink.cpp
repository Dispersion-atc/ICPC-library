struct LowLink {
  int n;
  vi used, ord, low, art;
  vvi g;
  vector<pair<int, int>> bridge;

  LowLink(int n, vvi &g) : n(n), g(g), used(n, 0), ord(n, 0), low(n, 0) {
    int k = 0;
    rep(i, n) if (used[i] == 0) k = dfs(i, -1, k);
  };

  int dfs(int v, int p, int k) {
    used[v] = 1;
    ord[v] = k++;
    low[v] = ord[v];
    bool flag = false;
    int c = 0;
    for (auto u : g[v]) {
      if (used[u] == 0) {
        c++;
        k = dfs(u, v, k);
        low[v] = min(low[v], low[u]);
        flag |= (p != -1) && (low[u] >= ord[v]);
        if (ord[v] < low[u]) bridge.push_back({v, u});
      }
      elif (u != p) low[v] = min(low[v], ord[u]);
    }
    flag |= (p == -1 && c > 1);
    if (flag) art.push_back(v);
    return k;
  };
};