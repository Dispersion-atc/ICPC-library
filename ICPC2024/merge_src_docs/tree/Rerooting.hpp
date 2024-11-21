// Tree Path Composite Sum

int n;
vector<vector<pair<int, int>>> edge;
vector<mint> a, b, c;

using S = pair<mint, int>;
vector<S> dp1, dp2, ans;
S e() { return {0, 0}; }
S f(S res, int i) { return {res.first * b[i] + res.second * c[i], res.second}; }
S g(S res, int v) { return {res.first + a[v], res.second + 1}; }
S merge(S a, S b) { return {a.first + b.first, a.second + b.second}; }

void dfs1(int v, int p) {
  for (auto [u, id] : edge[v]) {
    if (u != p) {
      dfs1(u, v);
      dp1[v] = merge(dp1[v], f(dp1[u], id));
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
      R[i] = merge(R[i + 1], f(dp2[v], id));
    else
      R[i] = merge(R[i + 1], f(dp1[u], id));
  }

  S L = e();
  rep(i, s) {
    auto [u, id] = edge[v][i];
    if (u != p) {
      dp2[u] = g(merge(L, R[i + 1]), v);
      L = merge(L, f(dp1[u], id));
      dfs2(u, v);
    } else {
      L = merge(L, f(dp2[v], id));
    }
  }
  ans[v] = g(L, v);
}
