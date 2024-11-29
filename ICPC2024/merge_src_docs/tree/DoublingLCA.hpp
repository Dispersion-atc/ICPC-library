/*
- `LCA lca(N, G, root);`: 初期化．`N` は頂点数，`G` は隣接頂点リスト ，`root` は根
- `lca.up(v, d)` : 頂点 $v$ の $d$ 個上の祖先
- `lca.jump(u, v, i)` : 頂点 $u$ から $v$ のパス上の頂点列を $V_0, \ldots, V_k$ としたとき， $V_i$ を返す． $i > k$ なら $-1$ 
*/


struct LCA {
  int n, log;
  vvi G, table;
  vi dep;

  LCA(int n, vvi &G, int root) : n(n), G(G) {
    log = 1;
    while ((1 << log) < n) log++;
    table.assign(log, vi(n, -1));
    dep.assign(n, -1);
    dep[root] = 0;
    dfs(root, -1);
    rep(k, log - 1) {
      rep(i, n) {
        if (table[k][i] == -1)
          table[k + 1][i] = -1;
        else
          table[k + 1][i] = table[k][table[k][i]];
      }
    }
  }

  void dfs(int v, int p) {
    table[0][v] = p;
    for (auto u : G[v]) {
      if (u != p) {
        dep[u] = dep[v] + 1;
        dfs(u, v);
      }
    }
  }

  int up(int v, int d) {
    for (int i = log - 1; i >= 0; i--) {
      if ((d >> i) & 1) v = table[i][v];
    }
    return v;
  }

  int lca(int u, int v) {
    if (dep[u] > dep[v]) swap(u, v);
    v = up(v, dep[v] - dep[u]);
    if (u == v) return u;
    for (int i = log - 1; i >= 0; i--) {
      if (table[i][u] != table[i][v]) {
        u = table[i][u];
        v = table[i][v];
      }
    }
    return table[0][u];
  }

  // 以下必要に応じて

  int dist(int u, int v) {
    int l = lca(u, v);
    return dep[u] + dep[v] - 2 * dep[l];
  }

  int jump(int u, int v, int i) {
    int l = lca(u, v);
    int d1 = dep[u] - dep[l];
    if (i <= d1) {
      return up(u, i);
    }
    int d2 = dep[v] - dep[l];
    if (i <= d1 + d2) {
      return up(v, d1 + d2 - i);
    }
    return -1;
  }
};