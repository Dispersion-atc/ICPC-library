#line 1 "/mnt/c/Users/kashi/programming/icpc/ICPC-library/ICPC2024/src2/template/template.hpp"
#include <bits/stdc++.h>
using namespace std;

using ll = long long;
#define rep(i, n) for (ll i = 0; i < n; i++)
#define rep2(i, l, r) for (ll i = l; i < r; i++)

using vi = vector<int>;
using vvi = vector<vi>;
using vll = vector<ll>;

#define all(A) A.begin(), A.end()
#define elif else if
using pii = pair<ll, ll>;

bool chmin(auto &a, const auto &b) { return a > b ? a = b, 1 : 0; }
bool chmax(auto &a, const auto &b) { return a < b ? a = b, 1 : 0; }

struct IOSetup {
  IOSetup() {
    cin.tie(0);
    ios::sync_with_stdio(0);
  }
} iosetup;

template <class T>
void print(vector<T> a) {
  for (auto x : a) cerr << x << ' ';
  cout << endl;
}

void print(auto x) { cout << x << endl; }

template <class Head, class... Tail>
void print(Head &&head, Tail &&...tail) {
  cout << head << ' ';
  print(forward<Tail>(tail)...);
}

#line 1 "/mnt/c/Users/kashi/programming/icpc/ICPC-library/ICPC2024/src2/math/binary_gcd.hpp"
ll binary_gcd(ll x_, ll y_) {
  unsigned long long x = (x_ < 0 ? -x_ : x_), y = (y_ < 0 ? -y_ : y_);
  if (!x or !y) return x + y; // x == 0 or y == 0
  int n = countr_zero(x), m = countr_zero(y);
  x >>= n, y >>= m;
  while (x != y) {
    if (x > y) {
      x = (x - y) >> countr_zero(x - y);
    } else {
      y = (y - x) >> countr_zero(y - x);
    }
  }
  return x << (n > m ? m : n);
}
#line 3 "binary_gcd.cpp"

ll GCD(ll a, ll b) {
  if(b == 0) return a;
  return GCD(b, a % b);
}

// https://atcoder.jp/contests/abc118/tasks/abc118_c
void solve1() {
  ll N; cin >> N;
  vector<ll> A(N);
  for(auto &a : A) cin >> a;
  
  ll g = 0;
  for(auto a : A) g = binary_gcd(g, a);
  cout << g << endl;
  
  return;
}

int main() {
  solve1();
  
  return 0;
}
