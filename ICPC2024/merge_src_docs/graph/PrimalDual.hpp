/*
- `pair<ct, ft> min_cost_flow(ll s, ll t, ft limit)` : $s-t$ 間に流量 $limit$ 以下のフローを流せるだけ流すとき, 最大流量とコストの最小値を返す. 
- ACL の slope 的なことをやりたかったら, 流量 1 のフローを毎回流せばいい. 
*/

template<class ft = ll, class ct = ll>
struct PrimalDual {
  const ct INF = 1e18;
  struct edge {
    ll to, rev;
    ft cap;
    ct cost;
  };

  ll n, m;
  vector<vector<edge>> g;
  vector<array<ll, 2>> pos;
  vector<ct> pot, minc; // potential, min_cost
  vector<ll> pvs, pids; // prev_v, prev_id

  PrimalDual() = default;
  PrimalDual(ll n) : n(n), m(0), g(n) {}

  ll add_edge(ll from, ll to, ft cap, ct cost) {
    ll tid = g[to].size(), fid = g[from].size();
    g[from].push_back(edge{to, tid, cap, cost});
    g[to].push_back(edge{from, fid, 0, -cost});
    pos.push_back({from, fid});
    return m++;
  }

  pair<ft, ct> min_cost_flow(ll s, ll t, ft limit = 1e18) {
    ft f = 0;
    ct c = 0;
    using P = pair<ct, ll>;
    priority_queue<P, vector<P>, greater<P>> pq;
    pot.assign(n, 0);
    pvs.assign(n, -1);
    pids.assign(n, -1);

    while(limit > 0) {
      minc.assign(n, INF);
      minc[s] = 0;
      pq.emplace(minc[s], s);
      while(pq.size()) {
        auto [c, v] = pq.top();
        pq.pop();
        if(minc[v] < c) continue;
        rep(i, (ll)g[v].size()) {
          auto &e = g[v][i];
          ct nc = minc[v] + e.cost + pot[v] - pot[e.to];
          if(e.cap > 0 && minc[e.to] > nc) {
            minc[e.to] = nc;
            pvs[e.to] = v;
            pids[e.to] = i;
            pq.emplace(minc[e.to], e.to);
          }
        }
      }

      if(minc[t] == INF) break;
      rep(v, n) pot[v] += minc[v];
      ft addf = limit;
      for(ll v = t; v != s; v = pvs[v]) { chmin(addf, g[pvs[v]][pids[v]].cap); }
      limit -= addf;
      f += addf;
      c += addf * pot[t];
      for(ll v = t; v != s; v = pvs[v]) {
        auto &e = g[pvs[v]][pids[v]];
        e.cap -= addf;
        g[e.to][e.rev].cap += addf;
      }
    }
    return make_pair(f, c);
  }

  // get (from, to, cap, flow, cost)
  struct ar5 {
    ll from, to;
    ft cap, flow;
    ct cost;
  };
  ar5 get_edge(ll i) {
    assert(0 <= i && i < m);
    auto e = g[pos[i][0]][pos[i][1]];
    auto re = g[e.to][e.rev];
    return {pos[i][0], e.to, e.cap + re.cap, re.cap, e.cost};
  }
  vector<ar5> edges() {
    vector<ar5> ret(m);
    rep(i, m) ret[i] = get_edge(i);
    return ret;
  }
};