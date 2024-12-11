#include "../../merge_src_docs/template/24_template.hpp"
#include "../../merge_src_docs/data_structure/SWAG.hpp"

ll op1(ll a, ll b) {return min(a, b);}
ll e1() {return 1LL<<30;}

// https://onlinejudge.u-aizu.ac.jp/services/ice/?problemId=DSL_3_D
void solve1() {
  ll N, L; cin >> N >> L;
  vector<ll> A(N);
  for(auto &a : A) cin >> a;
  
  SWAG<ll, op1, e1> swag;
  rep(i, N) {
    swag.push(A[i]);
    if(i >= L-1) {
      cout << swag.query() << " \n"[i+1==N];
      swag.pop();
    }
  }
  
  return;
}

int main() {
  solve1();
  
  return 0;
}
