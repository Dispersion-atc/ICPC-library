---
title: LazySegtree
documentation_of: //src/data-structure/LazySegtree.cpp
---

## 使い方
- 基本的には acl と同じ
- `lazysegtree<S, op, e, F, mapping, composition, id> seg(vector<S> v);` : 初期化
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

