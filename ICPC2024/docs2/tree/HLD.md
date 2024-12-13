---
title: HLD
documentation_of: //src/tree/HLD.cpp
---

## 使い方
- `HLD hld(g);` : HLD の初期化

### 頂点に情報がのるとき
- 頂点 $v$ の情報は列の `hld.vid[v]` 番目に乗る
```c++
rep(i, N) B[hld.vid[i]] = A[i];
segtree<S, op, e> seg(B);
```
- 非可換のときは逆方向の列も作る
```c++
reverse(B.begin(), B.end());
segtree<S, op, e> seg_rev(B);
```
- 更新は `seg.set(hld.vid[pos], val);`
  - 非可換のときは `seg_rev.set(N - hld.vid[pos] - 1, val);` も
- 可換のときのパスクエリ
```c++
auto [L, R] = hld.query(u, v);
S tmp = e();
for (auto [l, r] : L) tmp = op(tmp, seg.prod(l, r));
for (auto [l, r] : R) tmp = op(tmp, seg.prod(l, r));
```
- 非可換のときのパスクエリ
```c++
auto [L, R] = hld.query(a, b);
S tmp = e();
for (auto [l, r] : L) tmp = op(tmp, seg_rev.prod(N - r, N - l));
for (auto [l, r] : R) tmp = op(tmp, seg.prod(l, r));
```

### 辺に情報がのるとき
- 辺 `(p, v)` (`p` が親)の情報は列の `hld.vid[v]` 番目に乗る
```c++
for (auto [u, v, w] : edges) {
  if (hld.par[u] == v) A[hld.vid[u]] = w;
  else A[hld.vid[v]] = w;
}
```
- パスクエリは `hld.query(u, v, true)` で取得して，あとは頂点に情報がのるときと同様

### verify
- https://judge.yosupo.jp/submission/244535 (Vertex Add Path Sum)
- https://judge.yosupo.jp/submission/244533 (Lowest Common Ancestor)
- https://judge.yosupo.jp/submission/244536 (Vertex Set Path Composite)
- https://atcoder.jp/contests/ABC294/submissions/59094966 (Distance Queries on Tree, 辺に情報が載るやつ)
- https://judge.yosupo.jp/submission/254682 (2024/12/06 Vertex Set Path Composite)
- https://atcoder.jp/contests/ABC294/submissions/60480656 (2024/12/06 Distance Queries on Tree)
- https://judge.u-aizu.ac.jp/onlinejudge/review.jsp?rid=10001483#2 (2024-12-14 disp, JAG2012 SC Day4-D Do use segment tree)
