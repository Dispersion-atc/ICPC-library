#include <bits/stdc++.h>
using namespace std;

using ll = long long;
using vi = vector<int>;
using vvi = vector<vi>;
using vll = vector<ll>;
using pii = pair<ll, ll>;

#define rep(i, n) for(ll i = 0; i < (n); i++)
#define rep2(i, l, r) for(ll i = (l); i < (r); i++)
#define all(A) A.begin(), A.end()
#define elif else if

#ifdef _DEBUG
constexpr int deb = 1;
#else
constexpr int deb = 0;
#endif

bool chmin(auto &a, auto b) { return a > b ? a = b, 1 : 0; }
bool chmax(auto &a, auto b) { return a < b ? a = b, 1 : 0; }

struct IOS {
  IOS() {
    cin.tie(0);
    ios::sync_with_stdio(0);
  }
} iosetup;

template<class T>
void print(vector<T> a) {
  cout << "[";
  for(auto x : a) cout << x << ", ";
  cout << "]" << endl;
}

void print(auto ...vs){
  ((cout << vs << ' '), ...) << endl;
}