/*
- `vector<pair<int, int>> matching = Bipartite_Matching(L, R, edges);`
最大マッチングの取得．L, R はそれぞれの頂点数
*/

mt19937 engine;
vector<pair<int, int>> Bipartite_Matching(int n, int m,
                                         vector<pair<int, int>> edges) {
  shuffle(edges.begin(), edges.end(), engine);
  vi G(edges.size()), L(n, -1), R(m, -1), deg(n + 1), a, p, q(n);
  for(auto &[x, y] : edges) deg[x]++;
  rep(i, n) deg[i + 1] += deg[i];
  for(auto &[x, y] : edges) G[--deg[x]] = y;
  while(true) {
    a.assign(n, -1), p.assign(n, -1);
    int t = 0;
    rep(i, n) {
      if(L[i] == -1) { q[t++] = a[i] = p[i] = i; }
    }
    bool match = false;
    rep(i, t) {
      int x = q[i];
      if(L[a[x]] != -1) continue;
      rep2(j, deg[x], deg[x + 1]) {
        int y = G[j];
        if(R[y] == -1) {
          while(y != -1) {
            R[y] = x;
            swap(L[x], y);
            x = p[x];
          }
          match = true;
          break;
        }
        if(p[R[y]] == -1) {
          q[t++] = y = R[y];
          p[y] = x;
          a[y] = a[x];
        }
      }
    }
    if(!match) break;
  }
  vector<pair<int, int>> res;
  rep(i, L.size()) {
    if(L[i] != -1) res.push_back({i, L[i]});
  }
  return res;
}