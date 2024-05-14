#include <bits/stdc++.h>
using namespace std;

/*
SegmentTree(n, f, M1) : n はサイズ、f はマージする二項演算子、M1 はモノイドの単位元
seg(k, x) : k 番目の要素に x を代入 
build() : セグメント木を構築 
query(a, b) : 区間 [a, b) に対する結果を返す 
update(k, x) : k 番目の要素を x に変更し、木の更新も行う 
operator[k] : k 番目の要素を返す

find_first(a, check) : 区間 [a, x) が check を満たす最初の要素位置 x を返す 
find_last(b, check) : 区間 [x, b) が check を満たす最後の要素位置 x を返す
  - check の型は Function< bool(Monoid) > : query(a, x) の値を引数にとり、bool 値を返す関数
  - 目的の x が見つからない場合は -1 を返すことに注意
*/
template <typename Monoid>
struct SegmentTree {
  using F = function<Monoid(Monoid, Monoid)>;

  int sz;
  vector<Monoid> seg;

  const F f;
  const Monoid M1;

  SegmentTree(int n, const F f, const Monoid &M1) : f(f), M1(M1) {
    sz = 1;
    while (sz < n) sz <<= 1;
    seg.assign(2 * sz, M1);
  }

  void set(int k, const Monoid &x) { seg[k + sz] = x; }

  void build() {
    for (int k = sz - 1; k > 0; k--) {
      seg[k] = f(seg[2 * k + 0], seg[2 * k + 1]);
    }
  }

  void update(int k, const Monoid &x) {
    k += sz;
    seg[k] = x;
    while (k >>= 1) {
      seg[k] = f(seg[2 * k + 0], seg[2 * k + 1]);
    }
  }

  Monoid query(int a, int b) {
    Monoid L = M1, R = M1;
    for (a += sz, b += sz; a < b; a >>= 1, b >>= 1) {
      if (a & 1) L = f(L, seg[a++]);
      if (b & 1) R = f(seg[--b], R);
    }
    return f(L, R);
  }

  Monoid operator[](const int &k) const { return seg[k + sz]; }

  template <typename C>
  int find_subtree(int a, const C &check, Monoid &M, bool type) {
    while (a < sz) {
      Monoid nxt = type ? f(seg[2 * a + type], M) : f(M, seg[2 * a + type]);
      if (check(nxt)) a = 2 * a + type;
      else M = nxt, a = 2 * a + 1 - type;
    }
    return a - sz;
  }

  template <typename C>
  int find_first(int a, const C &check) {
    Monoid L = M1;
    if (a <= 0) {
      if (check(f(L, seg[1]))) return find_subtree(1, check, L, false);
      return -1;
    }
    int b = sz;
    for (a += sz, b += sz; a < b; a >>= 1, b >>= 1) {
      if (a & 1) {
        Monoid nxt = f(L, seg[a]);
        if (check(nxt)) return find_subtree(a, check, L, false);
        L = nxt;
        ++a;
      }
    }
    return -1;
  }

  template <typename C>
  int find_last(int b, const C &check) {
    Monoid R = M1;
    if (b >= sz) {
      if (check(f(seg[1], R))) return find_subtree(1, check, R, true);
      return -1;
    }
    int a = sz;
    for (b += sz; a < b; a >>= 1, b >>= 1) {
      if (b & 1) {
        Monoid nxt = f(seg[--b], R);
        if (check(nxt)) return find_subtree(b, check, R, true);
        R = nxt;
      }
    }
    return -1;
  }
};

/*-- main --*/

// verified HERE : https://judge.yosupo.jp/submission/148358

using ll = long long;

ll op(ll a, ll b) {
  return a + b;
}

int main() {
  ll N, Q;
  cin >> N >> Q;
  SegmentTree<ll> seg(N, op, 0LL);
  for (int i = 0; i < N; ++i) {
    ll a;
    cin >> a;
    seg.set(i, a);
  }
  seg.build();

  while (Q--) {
    ll t;
    cin >> t;

    if (t == 0) {
      ll p, x;
      cin >> p >> x;
      seg.update(p, seg[p] + x);
    } else {
      ll l, r;
      cin >> l >> r;
      cout << seg.query(l, r) << endl;
    }
  }

  return 0;
}
