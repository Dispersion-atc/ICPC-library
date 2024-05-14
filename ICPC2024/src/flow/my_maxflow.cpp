#include <bits/stdc++.h>
using namespace std;

/*
add_edge(int from, int to, int cap) :
  頂点 from から to に、容量 cap の辺を張る
max_flow(int s, int t) :
  頂点 s から t への最大流を返す。O(F m) time
partial_flow(int s, int t, int limit) :
  流量制限 limit を加えたうえで最大流を流す

FordFulkerson による最大流
特徴：max_flow を呼び出したのちに、add_edge が可能
(max_flow は「前回の状態からどれだけ流せるか」を返すので、
flow を流す場所 s, t を変えるとおかしな結果になる)
*/
template <class flow_t = long long>
struct FordFulkerson {
  // edge[e.rev][e.to] で逆辺参照
  struct edge {
    int to;
    int rev;
    flow_t cap;
  };

  int siz;
  vector<vector<edge>> graph;
  vector<bool> used;

  FordFulkerson(int n) : siz(n), graph(n), used(siz, false) {}

  void add_edge(int from, int to, flow_t cap) {
    assert(from < siz && to < siz);
    graph[from].emplace_back((edge){to, (int)graph[to].size(), cap});
    graph[to].emplace_back((edge){from, (int)graph[from].size() - 1, 0});  // -1 大事！
  }

  flow_t dfs(int v, int target, flow_t flow) {
    if (v == target) {
      return flow;
    }
    used[v] = true;

    for (auto &e : graph[v]) {
      if (e.cap > 0 && !used[e.to]) {
        flow_t f = dfs(e.to, target, min(flow, e.cap));
        if (f > 0) {
          e.cap -= f;
          graph[e.to][e.rev].cap += f;
          return f;
        }
      }
    }
    return 0;
  }

  // max flow on s -> t
  flow_t max_flow(int s, int t) {
    flow_t flow = 0;
    flow_t INF = 1e9;  // INF の上限値に注意
    while (true) {
      used.assign(siz, false);
      flow_t f = dfs(s, t, INF);
      flow += f;

      if (f == 0) {
        return flow;
      }
    }
    // 絶対に到達しないはず
    return 0;
  }

  flow_t partial_flow(int s, int t, int limit) {
    flow_t flow = 0;
    while (true) {
      used.assign(siz, false);
      flow_t f = dfs(s, t, limit - flow);
      flow += f;

      if (f == 0) {
        return flow;
      }
    }
    // 絶対に到達しないはず
    return 0;
  }
};

/*-- main --*/

// verified HERE :
// https://judge.u-aizu.ac.jp/onlinejudge/review.jsp?rid=8017386#2

int main() {
  int V, E;
  cin >> V >> E;

  FordFulkerson<int> G(V);
  for (int i = 0; i < E; ++i) {
    int a, b, c;
    cin >> a >> b >> c;
    G.add_edge(a, b, c);
  }

  cout << G.max_flow(0, V - 1) << endl;

  return 0;
}
