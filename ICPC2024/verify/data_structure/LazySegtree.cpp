#include "../../merge_src_docs/template/24_template.hpp"
#include "../../merge_src_docs/data_structure/LazySegtree.hpp"

const ll ID = 1LL<<30;
struct S1 {
  ll val, siz;
  S1() : val(0), siz(1) { }
  S1(ll v, ll s) : val(v), siz(s) { }
};
S1 op1(S1 a, S1 b) {return S1(a.val + b.val, a.siz + b.siz);}
S1 e1() {return S1();}
using F1 = ll;
S1 mapping1(F1 f, S1 x) {
  return (f == ID ? x : S1(f * x.siz, x.siz));
}
ll composition1(ll f, ll g) {
  return (f == ID ? g : f);
}
ll id1() {return ID;}

// https://onlinejudge.u-aizu.ac.jp/services/ice/?problemId=DSL_2_I
void solve1() {
  ll N, Q; cin >> N >> Q;
  lazysegtree<S1, op1, e1, F1 ,mapping1, composition1, id1> seg(N);
  while(Q--) {
    ll t; cin >> t;
    if(t == 0) {
      ll l, r, x; cin >> l >> r >> x;
      r++;
      seg.apply(l, r, x);
    }
    else if(t == 1) {
      ll l, r; cin >> l >> r;
      r++;
      cout << seg.prod(l, r).val << '\n';
    }
    
    // rep(i, N) cout << seg.get(i).val << ' ';
    // cout << '\n';
  }
  
  return;
}

int main() {
  solve1();
  
  return 0;
}
