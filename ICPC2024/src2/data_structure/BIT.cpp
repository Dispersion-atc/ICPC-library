#include <bits/stdc++.h>
using namespace std;
using ll = long long;

// 内部では 1-based index で管理している点に注意
// 関数引数は 0-based index で ok
struct BIT {
  ll n;
  vector<ll> data;
  
  BIT() = default;
  BIT(ll n) : n(n), data(n + 1, 0) { }
  
  // a_x += val;
  void add(ll x, ll val) {
    x++;
    for ( ; x <= n; x += x & -x) data[x] += val;
    return;
  }
  
  // sum of a[0, x)
  ll sum(ll x) {
    ll ret = 0;
    for ( ; x > 0; x -= x & -x) ret += data[x];
    return ret;
  }
  
  // sum of a[lx, rx)
  ll sum(ll lx, ll rx) {
    return sum(rx) - sum(lx);
  }
  
};

int main() {
  vector<ll> A{3, 1, 4, 1, 5};
  
  BIT fw(A.size());
  for (ll i = 0; i < A.size(); ++i) fw.add(i, A[i]);
  for (ll i = 0; i <= A.size(); ++i) cout << fw.sum(i) << ' ';
  cout << endl;
  // [0, 3, 4, 8, 9, 14] -> OK
  
  return 0;
}