#include <bits/stdc++.h>
using namespace std;

using G = vector<vector<int>>;
struct SCC {
  int n;
  const G &g;
  G edge, redge;
  vector<int> comp, order,
    used;  // comp にグループの番号が振られる

  SCC(int n, G &g) : n(n), g(g), edge(n), redge(n), comp(n, -1), used(n) {
    for (int i = 0; i < n; i++) {
      for (auto e : g[i]) {
        edge[i].emplace_back(e);
        redge[e].emplace_back(i);
      }
    }
  }

  void dfs(int idx) {
    if (used[idx]) return;
    used[idx] = true;
    for (int to : edge[idx]) dfs(to);
    order.emplace_back(idx);
  }

  void rdfs(int idx, int cnt) {
    if (comp[idx] != -1) return;
    comp[idx] = cnt;
    for (int to : redge[idx]) rdfs(to, cnt);
  }

  G build() {
    // 強連結成分ごとに，トポソ順で返す
    G t;
    for (int i = 0; i < n; i++) dfs(i);
    reverse(order.begin(), order.end());
    int ptr = 0;
    for (int i : order) {
      if (comp[i] == -1) {
        rdfs(i, ptr), ptr++;
      }
    }

    t.resize(ptr);
    for (int i = 0; i < n; i++) {
      t[comp[i]].emplace_back(i);
    }
    return t;
  }
};
