struct LCA {
  int n;
  vvi G, st;
  vi dep, S, FS;

  int LOG(int i) { return 31 - __builtin_clz(i); }

  LCA(int n, vvi &G, int root) : n(n), G(G) {
    dep.assign(n, -1);
    FS.resize(n);
    dep[root] = 0;
    dfs(root, -1);
    int L = S.size();
    st.resize(LOG(L) + 1);
    st[0] = S;
    int b = 1;
    rep(i, LOG(L)) {
      int sz = st[i].size() - b;
      st[i + 1].resize(sz);
      rep(j, sz) {
        int u = st[i][j];
        int v = st[i][j + b];
        st[i + 1][j] = (dep[u] <= dep[v]) ? u : v;
      }
      b *= 2;
    }
  }

  void dfs(int v, int p) {
    FS[v] = S.size();
    S.push_back(v);
    for (auto u : G[v]) {
      if (u != p) {
        dep[u] = dep[v] + 1;
        dfs(u, v);
        S.push_back(v);
      }
    }
  }

  int lca(int u, int v) {
    int x = FS[u], y = FS[v];
    if (x > y) swap(x, y);
    int l = LOG(y - x + 1);
    int px = st[l][x], py = st[l][y - (1 << l) + 1];
    return (dep[px] <= dep[py]) ? px : py;
  }
};