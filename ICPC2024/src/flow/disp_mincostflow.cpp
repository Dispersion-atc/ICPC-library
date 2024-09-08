#include <bits/stdc++.h>
using namespace std;

/*
(min_cost_flow の最小流量制限をつける方法)
(b-flow で考える方針より遅いっぽい)
0. 本来流すべき頂点を s-t、流すべき流量を F とする
1. 超頂点 S, T を作り、次のように辺を貼る
  - S -> s に (F, 0) の辺
  - t -> T に (F, 0) の辺
2. u -> v に ([low, high], cost) の辺を貼りたいとき、
  - u -> v に (high - low, cost) の辺
  - S -> v に (low, cost) の辺
  - u -> T に (low, 0) の辺
を貼る
3. 最小流量の和を minflow として、
S-T 間に流量 F + minflow を流した時のコストが答え
*/

/*
目的：mincost flow を求める
*/
template <class flow_t = long long, class cost_t = long long>
struct PrimalDual {
  const cost_t INF;

  // edge[e.rev][e.to] で逆辺参照
  struct edge {
    int to;
    int rev;
    flow_t cap;
    cost_t cost;
  };

  int siz;
  vector<vector<edge>> graph;
  vector<cost_t> potential, min_cost;
  vector<int> prev_v, prev_id;

  PrimalDual(int n) : siz(n), INF(1e18), graph(n) {}

  void add_edge(int from, int to, flow_t cap, cost_t cost) {
    assert(from < siz && to < siz);
    graph[from].emplace_back((edge){to, (int)graph[to].size(), cap, cost});
    graph[to].emplace_back((edge){from, (int)graph[from].size() - 1, 0, -cost});  // -1 大事！
  }

  // min cost flow on s -> t with flow quantity f
  cost_t min_cost_flow(int s, int t, flow_t f) {
    cost_t ret = 0;
    using Pi = pair<cost_t, int>;
    priority_queue<Pi, vector<Pi>, greater<Pi>> pq;
    potential.assign(siz, 0);
    prev_v.assign(siz, -1);
    prev_id.assign(siz, -1);

    while (f > 0) {
      // dijkstra
      min_cost.assign(siz, INF);
      pq.emplace(0, s);
      min_cost[s] = 0;

      while (!pq.empty()) {
        auto [cost, v] = pq.top();
        pq.pop();

        if (min_cost[v] < cost) {
          continue;
        }
        for (int i = 0; i < graph[v].size(); ++i) {
          auto &e = graph[v][i];
          cost_t next_cost = min_cost[v] + e.cost + (potential[v] - potential[e.to]);
          if (e.cap > 0 && min_cost[e.to] > next_cost) {
            min_cost[e.to] = next_cost;
            prev_v[e.to] = v;
            prev_id[e.to] = i;
            pq.emplace(min_cost[e.to], e.to);
          }
        }
      }

      // フローを流せない場合
      if (min_cost[t] == INF) {
        return -1;
      }

      // ポテンシャル・辺容量などの更新
      for (int v = 0; v < siz; ++v) {
        potential[v] += min_cost[v];
      }
      flow_t addflow = f;
      for (int v = t; v != s; v = prev_v[v]) {
        addflow = min(addflow, graph[prev_v[v]][prev_id[v]].cap);
      }
      f -= addflow;
      ret += addflow * potential[t];
      for (int v = t; v != s; v = prev_v[v]) {
        auto &e = graph[prev_v[v]][prev_id[v]];
        e.cap -= addflow;
        graph[e.to][e.rev].cap += addflow;
      }
    }
    return ret;
  }
};

/*-- main --*/
// verified HERE :
// https://judge.u-aizu.ac.jp/onlinejudge/review.jsp?rid=8026949#1

int main() {
  int V, E, F;
  cin >> V >> E >> F;
  PrimalDual<long long, long long> mcf(V);
  for (int i = 0; i < E; ++i) {
    int u, v;
    cin >> u >> v;
    long long c, d;
    cin >> c >> d;

    mcf.add_edge(u, v, c, d);
  }
  cout << mcf.min_cost_flow(0, V - 1, F) << endl;

  return 0;
}
