#include "../../merge_src_docs/template/24_template.hpp"
#include "../../merge_src_docs/graph/Hungarian.hpp"

#include "../../merge_src_docs/math/binary_gcd.hpp"

// https://onlinejudge.u-aizu.ac.jp/services/ice/?problemId=1163
void solve1() {
  while(1) {
    ll N, M; cin >> N >> M;
    if(N + M == 0) break;
    
    vector<ll> B(N), R(M);
    for(auto &b : B) cin >> b;
    for(auto &r : R) cin >> r;
    
    ll C = max(N, M);
    vector mat(C, vector<ll>(C, 0));
    rep(i, N) {
      rep(j, M) {
        ll b = B[i], r = R[j];
        if(binary_gcd(b, r) > 1) mat[i][j] = -1;
      }
    }
    
    vector<int> P = hungarian(mat);
    ll res = 0;
    rep(i, N) res += mat[i][P[i]];
    res *= (-1);
    cout << res << '\n';
  }
  
  return;
}

int main() {
  solve1();
  
  return 0;
}
