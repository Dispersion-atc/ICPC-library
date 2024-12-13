#include "../../merge_src_docs/template/24_template.hpp"

int n;
vector<vector<pair<int, int>>> edge;

vector<S> dp1, dp2, ans;
S e() {}
S f(S res, int i) {}
S g(S res, int v) {}
S merge(S a, S b) {}

void dfs1(int v, int p) {
  for(auto [u, id] : edge[v]) {
    if(u != p) {
      dfs1(u, v);
      dp1[v] = merge(dp1[v], f(dp1[u], id));
    }
  }
  dp1[v] = g(dp1[v], v);
}

void dfs2(int v, int p) {
  int s = edge[v].size();
  vector<S> R(s + 1, e());
  for(int i = s - 1; i >= 0; i--) {
    auto [u, id] = edge[v][i];
    if(u == p) R[i] = merge(R[i + 1], f(dp2[v], id));
    else R[i] = merge(R[i + 1], f(dp1[u], id));
  }

  S L = e();
  rep(i, s) {
    auto [u, id] = edge[v][i];
    if(u != p) {
      dp2[u] = g(merge(L, R[i + 1]), v);
      L = merge(L, f(dp1[u], id));
      dfs2(u, v);
    }
    else { L = merge(L, f(dp2[v], id)); }
  }
  ans[v] = g(L, v);
}

// https://onlinejudge.u-aizu.ac.jp/services/ice/?problemId=1595
void solve1() {
  
  
  return;
}

int main() {
  solve1();
  
  return 0;
}