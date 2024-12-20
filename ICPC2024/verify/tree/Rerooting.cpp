#include "../../merge_src_docs/template/24_template.hpp"

using S = ll;

int n;
vector<vector<pair<int, int>>> edge;

vector<S> dp1, dp2, ans;
S e() {return 0LL;}
S f(S res, int i) {return res + 1;}
S g(S res, int v) {return res;}
S merge(S a, S b) {return max(a, b);}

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
  ll N; cin >> N;
  dp1.assign(N, e());
  dp2.assign(N, e());
  ans.resize(N);
  edge.assign(N, vector<pair<int, int>>());
  ll edge_id = 0;
  rep(i, N-1) {
    ll u, v; cin >> u >> v;
    u--, v--;
    edge[u].push_back({v, edge_id++});
    edge[v].push_back({u, edge_id++});
  }
  
  dfs1(0, -1);
  dfs2(0, -1);
  
  rep(i, N) {
    ll res = 2 * (N-1) - ans[i];
    cout << res << '\n';
  }
  
  return;
}

int main() {
  solve1();
  
  return 0;
}