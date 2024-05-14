vector<pair<int, int>> HopcroftKarp(int n, int m, vector<pair<int, int>> &edges) {
  // 左の頂点数が n, 右の頂点数が m の二部グラフのマッチング
  vector<int> G(edges.size()), L(n, -1), R(m, -1), deg(n + 1), a, p, q(n);
  for (auto &[x, y] : edges) deg[x]++;
  for (int i = 1; i <= n; i++) deg[i] += deg[i - 1];
  for (auto &[x, y] : edges) G[--deg[x]] = y;
  while (true) {
    a.assign(n, -1), p.assign(n, -1);
    int t = 0;
    for (int i = 0; i < n; i++) {
      if (L[i] == -1) {
        q[t++] = a[i] = p[i] = i;
      }
    }
    bool match = false;
    for (int i = 0; i < t; i++) {
      int x = q[i];
      if (L[a[x]] != -1) continue;
      for (int j = deg[x]; j < deg[x + 1]; j++) {
        int y = G[j];
        if (R[y] == -1) {
          while (y != -1) {
            R[y] = x;
            swap(L[x], y);
            x = p[x];
          }
          match = true;
          break;
        }
        if (p[R[y]] == -1) {
          q[t++] = y = R[y];
          p[y] = x;
          a[y] = a[x];
        }
      }
    }
    if (!match) break;
  }

  vector<pair<int, int>> res;

  for (int i = 0; i < (int)L.size(); i++) {
    if (L[i] != -1) res.push_back({i, L[i]});
  }
  return res;
}
