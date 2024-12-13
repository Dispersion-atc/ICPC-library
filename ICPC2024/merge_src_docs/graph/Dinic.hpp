/* 
- `vector<bool> min_cut(ll s)` : 頂点 $s$ から各頂点へ到達可能かを表す vector を返す. `flow(s, t)` の後に呼び出すことで $s-t$ カットが求まる. 
*/

template<class ft = ll>
struct Dinic {
  ll n, m;
  struct edge {
    ll to, rev;
    ft cap;
  };
  vector<vector<edge>> g;
  vector<array<ll, 2>> pos;

  Dinic() = default;
  Dinic(ll n) : n(n), m(0), g(n) {}

  ll add_edge(ll from, ll to, ft cap) {
    ll tid = g[to].size(), fid = g[from].size();
    g[from].push_back(edge{to, tid, cap});
    g[to].push_back(edge{from, fid, 0});
    pos.push_back({from, fid});
    return m++;
  }

  ft flow(ll s, ll t, ft limit = 1e18) {
    vector<ll> level(n), iter(n);

    auto bfs = [&]() {
      fill(all(level), -1);
      level[s] = 0;
      queue<ll> que;
      que.push(s);
      while(que.size()) {
        ll v = que.front();
        que.pop();
        for(auto e : g[v]) {
          if(e.cap == 0 || level[e.to] >= 0) continue;
          level[e.to] = level[v] + 1;
          if(e.to == t) return;
          que.push(e.to);
        }
      }
    };

    auto dfs = [&](auto self, ll v, ft up) {
      if(v == s) return up;
      ft res = 0;
      for(ll &i = iter[v]; i < (ll)g[v].size(); i++) {
        edge &e = g[v][i];
        if(level[v] <= level[e.to] || g[e.to][e.rev].cap == 0) continue;
        ft d = self(self, e.to, min(up - res, g[e.to][e.rev].cap));
        if(d <= 0) continue;
        g[v][i].cap += d;
        g[e.to][e.rev].cap -= d;
        res += d;
        if(res == up) return res;
      }
      level[v] = n;
      return res;
    };

    ft flow = 0;
    while(flow < limit) {
      bfs();
      if(level[t] == -1) break;
      fill(all(iter), 0);
      ft f = dfs(dfs, t, limit - flow);
      if(!f) break;
      flow += f;
    }
    return flow;
  }

  vector<bool> min_cut(ll s) {
    vector<bool> vis(n, false);
    queue<ll> que;
    que.push(s);
    while(que.size()) {
      ll v = que.front();
      que.pop();
      vis[v] = true;
      for(auto e : g[v]) {
        if(e.cap && !vis[e.to]) {
          vis[e.to] = true;
          que.push(e.to);
        }
      }
    }
    return vis;
  }

  // get (from, to, cap, flow)
  struct ar4 {
    ll from, to;
    ft cap, flow;
  };
  ar4 get_edge(ll i) {
    assert(0 <= i && i < m);
    auto e = g[pos[i][0]][pos[i][1]];
    auto re = g[e.to][e.rev];
    return {pos[i][0], e.to, e.cap + re.cap, re.cap};
  }
  vector<ar4> edges() {
    vector<ar4> ret(m);
    rep(i, m) ret[i] = get_edge(i);
    return ret;
  }
};