/*
- `AuxiliaryTree T(n, edge, 0);` で初期化
- 頂点列 `vector<int> vs` に対して `int r = T.query(vs);`
で補助的な木の根が返る．`vector<int> T.G[v]`
にその補助的な木に含まれる頂点の子が格納されている．
*/
struct AuxiliaryTree {
  int n, dum;
  vi L, R, last; // L, R: eular tour 上で頂点 v が登場する最初/最後の位置
  vvi edge, G;
  LCA lca;
  AuxiliaryTree(int n, vvi edge, int root)
      : n(n), edge(edge), G(n), lca(n, edge, root), L(n, 0), R(n, 0),
        last(n, -1) {
    dum = 0;
    dfs(0, -1);
  };

  void dfs(int v, int p) {
    L[v] = dum;
    dum++;
    for(auto u : edge[v])
      if(u != p) dfs(u, v);
    R[v] = dum;
    dum++;
  }

  int query(vi vs) {
    assert(vs.size() != 0);
    sort(vs.begin(), vs.end(),
         [&](int u, int v) { return L[u] < L[v]; }); // pre-order で sort
    int sz = vs.size();
    rep(i, sz - 1) vs.push_back(lca.lca(vs[i], vs[i + 1]));
    sort(vs.begin(), vs.end(),
         [&](int u, int v) { return L[u] < L[v]; }); // pre-order で sort
    vi stc;
    int prv = -1;
    for(auto v : vs) {
      if(prv == v) continue;
      prv = v;
      while(!stc.empty() && R[stc.back()] < L[v]) stc.pop_back();
      if(!stc.empty()) G[stc.back()].push_back(v);
      G[v].clear();
      stc.push_back(v);
    }
    return stc[0];
  }
};
