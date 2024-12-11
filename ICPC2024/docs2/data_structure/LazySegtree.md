---
title: LazySegtree
documentation_of: //src/data-structure/LazySegtree.cpp
---

## できること
長さ $n$ の配列 `a` と特定の条件を満たす演算子 `op` ・作用素 `mapping` に対し, 区間作用・区間演算を $O(\log{n})$ time で実行することができる. 

## 使い方
要約
- 基本的には acl と同じ. 二分探索だけ異なる.  

事前準備
- `S` : モノイドの型
- `S op(S a, S b)` : モノイドの演算
  - 結合則と単位元を要求する. 可逆性は不要. 
- `S e()` : モノイドの単位元
- `F` : 作用素の型
- `S mapping(F f, S x)` : op への作用素. f(x) を返すこと.
- `F composition(F f, F g)` : 作用素の合成関数. f(g(.)) を返す点に注意.
  - 準同型写像でなければならない. つまり, `f(op(a, b)) = op(f(a), f(b))` を満たす必要がある. 
- `F id()` : composition の単位元
  - 任意の $x \in S$ に対し, `id(x) = x` を満たす必要がある

メンバ関数
- `lazysegtree<S, op, e, F, mapping, composition, id>` : lazy segtree の宣言
- `lazysegtree<S, op, e, F, mapping, composition, id> seg(int n)` : 長さ $n$ の lazy segtree の宣言 (単位元 e() で初期化)
- `lazysegtree<S, op, e, F, mapping, composition, id> seg(vector<S> v)` : 配列 $v$ による初期化

- `S prod(int l, int r)` : `op(a[l], ..., a[r-1])` を返す. $l = r$ のときは `e()` を返す. 
- `void apply(int l, int r, F f)` : $i = l, \ldots, r-1$ に対し, `a[i] = f[a[i]]` と作用させる. 

----

- `void set(int p, S x)` : `a[p] = x` とする
- `S get(int p)` : `a[p]` を返す
- `void apply(int p, F f)` : `a[p] = f[a[p]]` と作用させる
- `S all_prod()` : `prod(0, n)` を $O(1)$ time で求める

- `int max_right(int l, C check)`
  - `check(prod(l, r)) = true, check(prod(l, r + 1)) = false` を満たす $r$ を返す. 
  - `bool check(S x)` : 目的の関数であり `check(e()) = true` を満たす必要がある.
- `int min_left(int r, C check)`
  - `check(prod(l, r)) = true, check(prod(l - 1, r)) = false` を満たす $l$ を返す. 
  - `check` の要件は上と同じ


- 二分探索だけ違う．
```c++
auto check = [&](int val) -> bool { return val < v; };
int ans = seg.max_right(l, check) ;
```


### verify
- https://judge.yosupo.jp/submission/244383 (Range Affine Range Sum)
- https://judge.yosupo.jp/submission/244387 (Range Set Range Composite)
- https://atcoder.jp/contests/practice2/submissions/59070539 (二分探索)
- https://atcoder.jp/contests/practice2/submissions/59072493 (ACLPC の Lazy Segment Tree)
- https://judge.u-aizu.ac.jp/onlinejudge/review.jsp?rid=9980791 (2024-12-10 disp, AOJ DSL_2_I)
