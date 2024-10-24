int n;
vector<vector<pair<int, int>>> edge;

using S = pair<mint, int>;
vector<S> dp1, dp2, ans;
S e() { return; }
S f(S res, int v, int i) { return; }
S g(S res, int v) { return; }
S merge(S a, S b) { return; }

void dfs1(int v, int p) {
  for (auto [u, id] : edge[v]) {
    if (u != p) {
      dfs1(u, v);
      dp1[v] = merge(dp1[v], f(dp1[u], v, id));
    }
  }
  dp1[v] = g(dp1[v], v);
}

void dfs2(int v, int p) {
  int s = edge[v].size();
  vector<S> R(s + 1, e());
  for (int i = s - 1; i >= 0; i--) {
    auto [u, id] = edge[v][i];
    if (u == p)
      R[i] = merge(R[i + 1], f(dp2[v], v, id));
    else
      R[i] = merge(R[i + 1], f(dp1[u], v, id));
  }

  S L = e();
  rep(i, s) {
    auto [u, id] = edge[v][i];
    if (u != p) {
      dp2[u] = g(merge(L, R[i + 1]), v);
      L = merge(L, f(dp1[u], v, id));
      dfs2(u, v);
    } else {
      L = merge(L, f(dp2[v], v, id));
    }
  }
  ans[v] = g(L, v);
}