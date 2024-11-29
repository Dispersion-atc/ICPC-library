/*
- SCC(int n, vector<pair<int, int>>g) で初期化．辺は (from, to) の順．
- scc.graph で acl と同じような「頂点のリスト」のリストが得られる．
*/

struct SCC {
  int n;
  vi cmp, order, use;
  vvi g, rg, group;

  SCC(int n, vector<pair<int, int>> edge)
      : n(n), g(n), rg(n), cmp(n, -1), use(n) {
    for(auto [frm, to] : edge) {
      g[frm].push_back(to);
      rg[to].push_back(frm);
    }
    rep(i, n) dfs(i);
    int c = 0;
    rep(i, n) c += rdfs(order[n - 1 - i], c);
    group.resize(c);
    rep(i, n) group[cmp[i]].push_back(i);
  }

  void dfs(int v) {
    if(use[v]) return;
    use[v] = 1;
    for(auto to : g[v]) dfs(to);
    order.push_back(v);
  }

  int rdfs(int v, int c) {
    if(cmp[v] != -1) return 0;
    cmp[v] = c;
    for(auto to : rg[v]) rdfs(to, c);
    return 1;
  }
};