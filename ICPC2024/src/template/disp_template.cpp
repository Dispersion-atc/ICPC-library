#include <bits/stdc++.h>
using namespace std;

// pragma
#pragma GCC target("avx2")
#pragma GCC optimize("O3")
#pragma GCC optimize("unroll-loops")

// 浮動小数点数の高速化
#pragma GCC target("sse,sse2,sse3,ssse3,sse4,popcnt,abm,mmx,avx,tune=native")

// input / output speed up
struct IOSetup {
  IOSetup() {
    cin.tie(0);
    ios::sync_with_stdio(0);
  }
} iosetup;

using ll = long long;
using ld = long double;

#define rep(i, n) for (ll i = 0; i < (n); ++i)

void print(vector<T> a) {
  for (int i = 0; i < a.size(); i++) {
    cout << a[i] << " \n"[i + 1 == a.size()];
  }
}

template <class T>
void print(T x) {
  cout << x << '\n';
}

template <class Head, class... Tail>
void print(Head &&head, Tail &&...tail) {
  cout << head << ' ';
  print(forward<Tail>(tail)...);
}

template <class T>
bool chmax(T &a, const T &b) {
  if (a < b) {
    a = b;
    return 1;
  }
  return 0;
}
template <class T>
bool chmin(T &a, const T &b) {
  if (b < a) {
    a = b;
    return 1;
  }
  return 0;
}

int main() {
  return 0;
}
