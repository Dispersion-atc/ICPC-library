#include "../../merge_src_docs/template/24_template.hpp"
#include "../../merge_src_docs/graph/OffDyCon.hpp"

// https://onlinejudge.u-aizu.ac.jp/services/ice/?problemId=2235
void solve1() {
  ll N, Q; cin >> N >> Q;
  
  OffDyCon dycon(N, Q);
  vector<array<ll, 2>> query(Q);
  vector<ll> is3(Q, 0);
  
  rep(q, Q) {
    ll t, u, v; cin >> t >> u >> v;
    query[q] = {u, v};
    
    if(t == 1) dycon.insert(q, u, v);
    else if(t == 2) dycon.erase(q, u, v);
    else if(t == 3) is3[q] = 1;
  }
  dycon.build();
  
  vector<ll> res(Q, 0);
  auto func = [&](ll t) -> void {
    auto [u, v] = query[t];
    res[t] = dycon.uf.same(u, v);
    return;
  };
  dycon.run(func);
  
  rep(i, Q) {
    if(is3[i]) cout << (res[i] ? "YES" : "NO") << '\n';
  }
  
  return;
}

int main() {
  solve1();
  
  return 0;
}
