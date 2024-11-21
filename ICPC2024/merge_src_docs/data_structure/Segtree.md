## 使い方
- 基本的には acl と同じ
- `segtree<S, op, e> seg(vector<S> v)` で初期化．
- 二分探索だけ違う
```cpp
auto check = [&](int val) -> bool { return val < v; };
int r = seg.max_right(l, check);
```