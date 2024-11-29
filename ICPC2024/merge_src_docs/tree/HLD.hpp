struct HLD {
  int n;
  vvi g;
  vi sz, head, vid, rev, par;

  HLD(vvi g) : n(g.size()), g(g) {
    sz.resize(n);
    head.resize(n);
    vid.resize(n);
    rev.resize(n);
    par.resize(n);

    dfs_sz(0, -1);
    int t = 0;
    dfs_hld(0, -1, t);
  }

  void dfs_sz(int v, int p) {
    auto &es = g[v];
    if(p != -1) es.erase(find(es.begin(), es.end(), p));
    sz[v] = 1;
    for(auto &u : es) {
      if(u == p) continue;
      dfs_sz(u, v);
      sz[v] += sz[u];
      if(sz[u] > sz[es[0]]) swap(u, es[0]);
    }
  }

  void dfs_hld(int v, int p, int &t) {
    vid[v] = t++;
    rev[vid[v]] = v;
    par[v] = p;
    for(auto u : g[v]) {
      if(u == p) continue;
      head[u] = (u == g[v][0] ? head[v] : u);
      dfs_hld(u, v, t);
    }
  }

  pair<vector<pair<int, int>>, vector<pair<int, int>>> query(int u, int v,
                                                             bool f = false) {
    vector<pair<int, int>> l, r;
    while(true) {
      if(head[u] == head[v]) break;
      if(vid[u] > vid[v]) {
        l.push_back({vid[head[u]], vid[u] + 1});
        u = par[head[u]];
      }
      else {
        r.push_back({vid[head[v]], vid[v] + 1});
        v = par[head[v]];
      }
    }
    if(vid[u] > vid[v]) l.push_back({vid[v] + f, vid[u] + 1});
    else r.push_back({vid[u] + f, vid[v] + 1});
    reverse(r.begin(), r.end());
    return {l, r};
  }

  int lca(int u, int v) {
    while(1) {
      if(vid[u] > vid[v]) swap(u, v);
      if(head[u] == head[v]) return u;
      v = par[head[v]];
    }
  }
};