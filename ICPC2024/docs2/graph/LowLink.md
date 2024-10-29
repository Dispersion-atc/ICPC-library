---
title: LowLink
documentation_of: //src/graph/LowLink.cpp
---

## 使い方
- `LowLink LL(n, g);` : 初期化
- `ord` は DFS 行きがけ順，`low` は以下で定義されるもの
  - `low[i]` : 頂点 `i` から後退辺を高々 1 回使って到達できる頂点集合を `L` として `min_{j in L} ord[j]`
- `bridge` に橋，`art` に関節点（articulation point）が列挙されている

### verify
- https://judge.u-aizu.ac.jp/onlinejudge/review.jsp?rid=9800119#1 (関節点)
- https://judge.u-aizu.ac.jp/onlinejudge/review.jsp?rid=9800121#1 (橋)
