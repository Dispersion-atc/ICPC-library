#include "../../merge_src_docs/template/24_template.hpp"
#include "../../merge_src_docs/graph/General_Matching.hpp"

// https://atcoder.jp/contests/joisc2016matching/tasks/joisc2016matching_a
void solve1() {
  ll T; cin >> T;
  while(T--) {
    ll N, M; cin >> N >> M;
    vector<pair<int, int>> edges(M);
    rep(i, M) {
      ll a, b; cin >> a >> b;
      edges[i] = {a, b};
    }
    
    vector<pair<int, int>> match = General_Matching(N, edges);
    vector<int> res(N, -1);
    for(auto [a, b] : match) {
      res[a] = b, res[b] = a;
    }
    
    rep(i, N) cout << res[i] << " \n"[i+1==N];
  }
  
  return;
}

int main() {
  solve1();
  
  return 0;
}
