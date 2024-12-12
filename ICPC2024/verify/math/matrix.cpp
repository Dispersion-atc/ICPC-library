#include "../../merge_src_docs/template/24_template.hpp"

ll modpow(ll x, ll k, ll mod) {
  ll v = 1;
  while(k) {
    if(k & 1) v = v * x % mod;
    x = x * x % mod;
    k >>= 1;
  }
  return v;
}

#include "../../merge_src_docs/math/matrix.hpp"

#include "../../merge_src_docs/data_structure/UnionFind.hpp"

// https://atcoder.jp/contests/jsc2021/tasks/jsc2021_g
void solve1() {
  mod = (ll)1e9 + 7;
  
  ll N; cin >> N;
  vector A(N, vector<ll>(N, 0));
  rep(i, N) rep(j, N) cin >> A[i][j];
  
  dsu uf(N);
  bool flg = false;
  rep(i, N) rep2(j, i+1, N) {
    if(A[i][j] == 1 && !uf.merge(i, j)) flg = true;
  }
  if(flg) {
    cout << 0 << endl;
    return;
  }
  
  ll M = 0;
  vector<ll> num(N, -1);
  rep(i, N) {
    ll r = uf.find(i);
    if(num[r] == -1) num[r] = M++;
    num[i] = num[r];
  }
  
  vector lap(M, vector<ll>(M, 0));
  rep(i, N) rep(j, N) {
    ll a = num[i], b = num[j];
    if(A[i][j] == -1 && a != b) lap[a][b]--;
  }
  rep(i, M) lap[i][i] = -accumulate(all(lap[i]), 0LL);
  
  vector mat(M-1, vector<ll>(M-1, 0));
  rep(i, M-1) rep(j, M-1) mat[i][j] = lap[i][j];
  
  ll res = Gaussian_elimination(mat);
  if(M == 1) res = 1;
  cout << res << '\n';
  
  return;
}

int main() {
  solve1();
  
  return 0;
}