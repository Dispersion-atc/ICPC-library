---
title: Segtree
documentation_of: //src/data-structure/Segtree.cpp
---

## 使い方

- 型 `S`, 演算 `op`, 単位元 `e` を定義
  - Point Set Get Max なら `S = int`, `int op(int a, int b) { return max(a, b); }`, `e = -1`
- 宣言
  - 初期化が不要なら `segtree<S> seg(N, op, -1);`．このとき各値は `e` になる
  - 初期化が必要なら `segtree<S> seg(N, init, op, -1);`
- 二分探索
  - `max_right` : `check(op(a[l], a[l + 1], ..., a[r - 1])) = true` となる最大の $r$ を返す．
  - `min_left` : `check(op(a[l], a[l + 1], ..., a[r - 1])) = true` となる最小の $l$ を返す．
  - $l\leq j\land v\leq A[j]$ を満たす最小の $j$ の探す方法
```cpp
auto check = [&](int val) -> bool { return val < v; };
int r = seg.max_right(l, check);
```

### verify
- https://judge.yosupo.jp/submission/243863 (初期化なし)
- https://judge.yosupo.jp/submission/243864 (初期化あり)
- https://atcoder.jp/contests/practice2/submissions/59021428 (max_right, min_left)
- https://judge.yosupo.jp/submission/243867 (非可換モノイド)