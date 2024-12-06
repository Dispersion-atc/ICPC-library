/*
- 重心分解の過程を表す木において，根からの深さが `CD.dep` に，親が `CD.par` に記録される．`v` が根なら `CD.par[v] = -1`
- 頂点 `c` を通るパスの処理をする際の探索範囲：`c` を始点として BFS/DFS したときに `CD.dep[c] < CD.dep[v]` を満たす範囲
*/
struct CentroidDecomposition {
  int n;
  vvi g;
  vi sz, order, dep, par;

  CentroidDecomposition(int n, vvi g) : n(n), g(g), sz(n), dep(n, -1), par(n, -1){
    dfs(0, -1);
    calc(0, -1, 0);
  };

  int dfs(int v, int p) {
    sz[v] = 1;
    for (auto u : g[v]) {
      if (u != p) sz[v] += dfs(u, v);
    }
    return sz[v];
  }

  void calc(int v, int p, int d) {
    int now = v;
    while (true) {
      int nxt = -1;
      for (auto u : g[now]) {
        if (dep[u] == -1 && sz[u] * 2 > sz[now]) nxt = u;
      }
      if (nxt == -1) break;
      int rem = sz[now] - sz[nxt];
      sz[nxt] = sz[now];
      sz[now] = rem;
      now = nxt;
    }
    dep[now] = d;
    par[now] = p;
    for (auto u : g[now]) {
      if (dep[u] == -1) {
        calc(u, v, d + 1);
      }
    }
  }
};