#include "../../merge_src_docs/template/24_template.hpp"
#include "../../merge_src_docs/data_structure/Segtree.hpp"

ll op1(ll a, ll b) {return max(a, b);}
ll e1() {return -10;}
ll base1 = 0;
bool check1(ll x) {return x < base1;}

// https://atcoder.jp/contests/practice2/tasks/practice2_j
void solve1() {
  ll N, Q; cin >> N >> Q;
  vector<ll> A(N);
  for(auto &a : A) cin >> a;
  
  segtree<ll, op1, e1> seg(A);
  
  while(Q--) {
    ll t; cin >> t;
    if(t == 1) {
      ll x, v; cin >> x >> v;
      x--;
      seg.set(x, v);
    }
    else if(t == 2) {
      ll l, r; cin >> l >> r;
      l--, r--;
      r++;
      cout << seg.prod(l, r) << '\n';
    }
    else if(t == 3) {
      ll x, v; cin >> x >> v;
      x--;
      base1 = v;
      // print(base1, x, v);
      ll r = seg.max_right(x, check1);
      cout << r + 1 << '\n';
    }
  }
  
  return;
}

int main() {
  solve1();
  
  return 0;
}
