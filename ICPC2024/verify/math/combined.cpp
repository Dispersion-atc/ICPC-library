// #include "../../merge_src_docs/template/24_template.hpp"
#include <bits/stdc++.h>
using namespace std;

using ll = long long;
#define rep(i, n) for(ll i = 0; i < n; i++)
#define rep2(i, l, r) for(ll i = l; i < r; i++)

using vi = vector<int>;
using vvi = vector<vi>;
using vll = vector<ll>;

#define all(A) A.begin(), A.end()
#define elif else if
using pii = pair<ll, ll>;

bool chmin(auto &a, auto b) { return a > b ? a = b, 1 : 0; }
bool chmax(auto &a, auto b) { return a < b ? a = b, 1 : 0; }

struct IOSetup {
  IOSetup() {
    cin.tie(0);
    ios::sync_with_stdio(0);
  }
} iosetup;

template<class T>
void print(vector<T> a) {
  for(auto x : a) cout << x << ' ';
  cout << endl;
}

void print(auto x) { cout << x << endl; }

template<class Head, class... Tail>
void print(Head &&head, Tail &&...tail) {
  cout << head << ' ';
  print(forward<Tail>(tail)...);
}


ll modpow(ll x, ll k, ll mod) {
  ll v = 1;
  while(k) {
    if(k & 1) v = v * x % mod;
    x = x * x % mod;
    k >>= 1;
  }
  return v;
}

// #include "../../merge_src_docs/math/matrix.hpp"
ll mod;

using vvll = vector<vll>;
ll Gaussian_elimination(vvll& A, vvll& B) {
  ll det = 1;
  int r = A.size();
  assert(r == B.size());
  if (r == 0) return 0;
  int cA = A[0].size();
  int cB = B[0].size();
  int rk = 0;
  rep(i, cA) {
    for (int j = rk; j < r; j++) {
      if (A[j][i] != 0) {
        swap(A[rk], A[j]);
        swap(B[rk], B[j]);
        if (rk != j) det *= -1;
        break;
      }
    }
    if (i < r)det = (det * A[i][i]) % mod;
    if (rk >= r || A[rk][i] == 0) continue;
    ll d = modpow(A[rk][i], mod - 2, mod);
    for (ll& v : A[rk]) v = (v * d) % mod;
    for (ll& v : B[rk]) v = (v * d) % mod;
    rep(j, r) {
      if (rk == j) continue;
      ll e = A[j][i];
      for (int k = rk; k < cA; k++) {
        A[j][k] = (A[j][k] - (A[rk][k] * e) % mod + mod) % mod;
      }
      rep(k, cB) { B[j][k] = (B[j][k] - (B[rk][k] * e) % mod + mod) % mod; }
    }
    rk++;
  }
  //   rep(i,min(cA,r))det=(det*A[i][i])%mod;
  if (det < 0)det += mod;
  return det;
}
ll Gaussian_elimination(vvll& A) {
  vvll B(A.size(), vll(1, 0));
  return Gaussian_elimination(A, B);
}

//AX=B->(fund,basis)
pair<vll, vvll> LE(vvll& A, vll& B) {
  int N = A.size();
  int M = A[0].size();
  vvll C(N, vll(1));
  rep(i, N)C[i][0] = B[i];
  Gaussian_elimination(A, C);
  vll R(M);
  vvll AN;
  vector<int> US(M, -1), Left(N, -1);
  rep(i, N) {
    bool OK = (C[i][0] == 0);
    for (int j = 0; j < M; j++) {
      if (A[i][j] != 0) {
        assert(A[i][j] == 1);
        US[j] = i;
        R[j] = C[i][0];
        Left[i] = j;
        OK = 1;
        break;
      }
    }
    if (!OK)return { {},{} };
  }
  rep(j, M) {
    if (US[j] >= 0)continue;
    AN.push_back(vll(M, 0));
    AN.back()[j] = 1;
    rep(i, N)if (Left[i] != -1)AN.back()[Left[i]] = (mod - A[i][j]) % mod;
  }
  return { R,AN };
}

vvll inverse(vvll A) {
  int N = A.size();
  assert(N != 0 && N == A[0].size());
  vvll B(N, vll(N, 0));
  rep(i, N) B[i][i] = 1;
  ll det = Gaussian_elimination(A, B);
  return B;
}

// #include "../../merge_src_docs/data_structure/UnionFind.hpp"
struct dsu {
  int n;
  vi par;

  dsu(int n) : n(n), par(n, -1){};

  int find(int v) {
    if(par[v] < 0) return v;
    return par[v] = find(par[v]);
  }

  bool merge(int x, int y) {
    x = find(x);
    y = find(y);
    if(x == y) return false;
    if(par[x] > par[y]) swap(x, y);
    par[x] += par[y];
    par[y] = x;
    return true;
  }

  int size(int v) { return -par[find(v)]; }

  bool same(int x, int y) { return find(x) == find(y); }
};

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