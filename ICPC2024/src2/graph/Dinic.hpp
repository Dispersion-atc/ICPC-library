template<class ct = ll>
struct Dinic {
  ll n, m;
  struct edge {
    ll to, rev;
    ct cap;
  };
  vector<vector<edge>> g;
  
  Dinic() = default;
  Dinic(ll n) : n(n), m(0), g(n) {}
  
  ll add_edge(ll from, ll to, ct cap) {
    ll from_id = g[from].size();
    ll to_id = g[to].size();
    g[from].push_back(edge{to, to_id, cap});
    g[to].push_back(edge{from, from_id, 0});
    return ++m;
  }
  
  ct flow(ll s, ll t, ct limit = 1e18) {
    vector<ll> level(n), iter(n);
    
    auto bfs = [&]() {
      fill(all(level), -1);
      level[s] = 0;
      queue<ll> que;
      que.push(s);
      while (que.size()) {
        ll v = que.front();
        que.pop();
        for (auto e : g[v]) {
          if (e.cap == 0 || level[e.to] >= 0) continue;
          level[e.to] = level[v] + 1;
          if (e.to == t) return;
          que.push(e.to);
        }
      }
    };
    
    auto dfs = [&](auto self, ll v, ct up) {
      if (v == s) return up;
      ct res = 0;
      for (ll &i = iter[v]; i < (ll)g[v].size(); i++) {
        edge &e = g[v][i];
        if (level[v] <= level[e.to] || g[e.to][e.rev].cap == 0) continue;
        ct d = self(self, e.to, min(up - res, g[e.to][e.rev].cap));
        if (d <= 0) continue;
        g[v][i].cap += d;
        g[e.to][e.rev].cap -= d;
        res += d;
        if (res == up) return res;
      }
      level[v] = n;
      return res;
    };
    
    ct flow = 0;
    while (flow < limit) {
      bfs();
      if (level[t] == -1) break;
      fill(all(iter), 0);
      ct f = dfs(dfs, t, limit - flow);
      if (!f) break;
      flow += f;
    }
    return flow;
  }
  
  
  

};