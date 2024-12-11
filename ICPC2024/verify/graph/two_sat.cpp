#include "../../merge_src_docs/template/24_template.hpp"
#include "../../merge_src_docs/graph/SCC.hpp"
#include "../../merge_src_docs/graph/two_sat.hpp"

// https://codeforces.com/contest/776/problem/D
void solve1() {
  ll N, M; cin >> N >> M;
  vector<ll> R(N);
  for(auto &r : R) cin >> r;
  vector pos(N, vector<ll>());
  rep(i, M) {
    ll x; cin >> x;
    rep(j, x) {
      ll r; cin >> r;
      r--;
      pos[r].emplace_back(i);
    }
  }
  
  two_sat ts(M);
  rep(i, N) {
    assert((ll)pos[i].size() == 2);
    ll a = pos[i][0], b = pos[i][1];
    if(R[i] == 0) {
      ts.add_clause(a, 0, b, 0);
      ts.add_clause(a, 1, b, 1);
    }
    else if(R[i] == 1) {
      ts.add_clause(a, 0, b, 1);
      ts.add_clause(a, 1, b, 0);
    }
  }
  
  vector<int> vec = ts.calc();
  // print(vec);
  cout << (vec.size() ? "YES" : "NO") << '\n';
  
  return;
}

int main() {
  solve1();
  
  return 0;
}
