#include "../../merge_src_docs/template/24_template.hpp"
#include "../../merge_src_docs/tree/HLD.hpp"

#include "../../merge_src_docs/data_structure/LazySegtree.hpp"

struct S1 {
  int left, right, sum, max, siz;
  
  S1() = default;
  S1(int a) : left(a), right(a), sum(a), max(a), siz(1) { }
};

const int INF = 2e9;
const int ID = -INF;
S1 op1(S1 a, S1 b) {
  if(a.max == ID) return b;
  if(b.max == ID) return a;
  S1 c;
  c.left = max(a.left, a.sum + b.left);
  c.right = max(a.right + b.sum, b.right);
  c.sum = a.sum + b.sum;
  c.max = max({a.max, b.max, a.right + b.left});
  c.siz = a.siz + b.siz;
  return c;
}
S1 e1() {return S1(-INF);}

using F1 = int;
S1 mapping1(F1 f, S1 x) {
  if(f == ID) return x;
  S1 y;
  y.left = y.right = y.max = max(f, f * x.siz);
  y.sum = f * x.siz;
  y.siz = x.siz;  
  return y;
}
F1 composition1(F1 f, F1 g) {
  return (f == ID ? g : f);
}
F1 id1() {return ID;}

// https://onlinejudge.u-aizu.ac.jp/services/ice/?problemId=2450
void solve1() {
  int N, Q; cin >> N >> Q;
  vector<int> W(N);
  for(auto &w : W) cin >> w;
  vector graph(N, vector<int>());
  rep(i, N-1) {
    int u, v; cin >> u >> v;
    u--, v--;
    graph[u].emplace_back(v);
    graph[v].emplace_back(u);
  }
  
  HLD hld(graph);
  lazysegtree<S1, op1, e1, F1, mapping1, composition1, id1> seg(N), seg_rev(N);
  rep(i, N) {
    ll w = W[i];
    seg.set(hld.vid[i], S1(w));
    seg_rev.set(N-1-hld.vid[i], S1(w));
  }
  
  // {
  //   S1 tmp = seg.all_prod();
  //   cout << tmp.left << ' ' << tmp.right << ' ' << tmp.sum << ' ' << tmp.max << ' ' << tmp.siz << endl;
  // }
  
  while(Q--) {
    int t, a, b, c; cin >> t >> a >> b >> c;
    a--, b--;
    auto [L, R] = hld.query(a, b);
    
    if(t == 1) {
      for(auto [l, r] : L) {
        seg_rev.apply(N-r, N-l, c);
        seg.apply(l, r, c);
      }
      for(auto [l, r] : R) {
        seg.apply(l, r, c);
        seg_rev.apply(N-r, N-l, c);
      }
      
    }
    else {
      S1 ans = e1();
      for(auto [l, r] : L) {
        ans = op1(ans, seg_rev.prod(N-r, N-l));
      }
      for(auto [l, r] : R) {
        ans = op1(ans, seg.prod(l, r));
      }
      cout << ans.max << '\n';
    }
    
  }
  
  return;
}


int main() {
  solve1();
  
  return 0;
}