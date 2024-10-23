---
title: Segtree
documentation_of: //src/data-structure/Segtree.cpp
---

## 使い方
- 基本的には acl と同じ
- `segtree<S, op, e> seg(vector<S> v)` で初期化．
- 二分探索だけ違う
```cpp
auto check = [&](int val) -> bool { return val < v; };
int r = seg.max_right(l, check);
```

### verify
- https://judge.yosupo.jp/submission/244385 (Point Add Range Sum)
- https://judge.yosupo.jp/submission/244386 (Point Set Range Composite)
- https://atcoder.jp/contests/practice2/submissions/59073385 (二分探索)
