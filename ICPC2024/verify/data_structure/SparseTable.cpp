#include "../../merge_src_docs/template/24_template.hpp"
#include "../../merge_src_docs/data_structure/SparseTable.hpp"

// https://onlinejudge.u-aizu.ac.jp/services/ice/?problemId=DSL_3_D
void solve1() {
  ll N, L; cin >> N >> L;
  vector<ll> A(N);
  for(auto &a : A) cin >> a;
  
  function<ll(ll, ll)> op = [](ll a, ll b) -> ll {return min(a, b);};
  
  SparseTable<ll> st(A, op);
  rep(i, N-L+1) {
    cout << st.query(i, i+L) << " \n"[i==N-L];
  }
  
  return;
}

int main() {
  solve1();
  
  return 0;
}
