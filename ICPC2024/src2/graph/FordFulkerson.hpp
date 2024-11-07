template<class ft = ll>
struct FordFulkerson {
  struct edge {
    ll to, rev;
    ft cap;
  };
  
  ll n;
  vector<vector<edge>> g;
  vector<bool> used;
  
  FordFulkerson() = default;
  FordFulkerson(ll n) : n(n), g(n), used(n, false) {}
  
  void add_edge(ll from, ll to, ft cap) {
    ll to_id = g[to].size(), from_id = g[from].size();
    g[from].push_back(edge{to, to_id, cap});
    g[to].push_back(edge{from, from_id, 0});
  }
  
  ft flow(ll s, ll t, ft limit = 1e18) {
    auto dfs = [&](auto self, ll v, ft up) {
      if (v == t) return up;
      used[v] = true;
      for (auto &e : g[v]) {
        if (e.cap > 0 && !used[e.to]) {
          ft f = self(self, e.to, min(up, e.cap));
          if (f > 0) {
            e.cap -= f;
            g[e.to][e.rev].cap += f;
            return f;
          }
        }
      }
      return ft(0);
    };
    
    ft flow = 0;
    while (true) {
      used.assign(n, false);
      ft f = dfs(dfs, s, limit - flow);
      if (f == 0) break;
      flow += f;
    }
    return flow;
  }
  
};