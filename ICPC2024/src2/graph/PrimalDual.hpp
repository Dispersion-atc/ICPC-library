template<class ft = ll, class ct = ll>
struct PrimalDual {
  const ct INF = 1e18;
  struct edge {
    ll to, rev;
    ft cap;
    ct cost;
  };
  
  ll n;
  vector<vector<edge>> g;
  vector<ct> pot, minc; // potential, min_cost
  vector<ll> pvs, pids; // prev_v, prev_id
  
  PrimalDual() = default;
  PrimalDual(ll nn) : n(nn), g(nn) {}
  
  void add_edge(ll from, ll to, ft cap, ct cost) {
    ll tid = g[to].size(), fid = g[from].size();
    g[from].push_back(edge{to, tid, cap, cost});
    g[to].push_back(edge{from, fid, 0, -cost});
  }
  
  ct min_cost_flow(ll s, ll t, ft f) {
    ct ret = 0;
    using P = pair<ct, ll>;
    priority_queue<P, vector<P>, greater<P>> pq;
    pot.assign(n, 0);
    pvs.assign(n, -1);
    pids.assign(n, -1);
    
    while (f > 0) {
      minc.assign(n, INF);
      minc[s] = 0;
      pq.emplace(minc[s], s);
      while (pq.size()) {
        auto [c, v] = pq.top();
        pq.pop();
        if (minc[v] < c) continue;
        rep(i, (ll)g[v].size()) {
          auto &e = g[v][i];
          ct nc = minc[v] + e.cost + pot[v] - pot[e.to];
          if (e.cap > 0 && minc[e.to] > nc) {
            minc[e.to] = nc;
            pvs[e.to] = v;
            pids[e.to] = i;
            pq.emplace(minc[e.to], e.to);
          }
        }
      }
      
      if (minc[t] == INF) return -1;
      rep(v, n) pot[v] += minc[v];
      ft addf = f;
      for (ll v = t; v != s; v = pvs[v]) {
        chmin(addf, g[pvs[v]][pids[v]].cap);
      }
      f -= addf;
      ret += addf * pot[t];
      for (ll v = t; v != s; v = pvs[v]) {
        auto &e = g[pvs[v]][pids[v]];
        e.cap -= addf;
        g[e.to][e.rev].cap += addf;
      }
    }
    return ret;
  }
  
};