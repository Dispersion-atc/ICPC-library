---
title: LowLink
documentation_of: //src/graph/LowLink.cpp
---

## 使い方
- `LowLink LL(n, g);` : 初期化
- `ord` は DFS 行きがけ順，`low` は以下で定義されるもの
  - `low[i]` : 頂点 `i` から後退辺を高々 1 回使って到達できる頂点集合を `L` として `min_{j in L} ord[j]`
- `LL.bridge` に橋，`LL.art` に関節点（articulation point）が列挙されている
- `LL.TwoEdgeCC()` : 二重辺連結成分分解をした頂点集合の列を返す
  - 二重辺連結成分分解：グラフから橋を全部削除したときの連結成分
  - 多重辺がある場合，`low` の扱いを少し変えないとダメっぽいので `low2` を作っている．
- `LL.BiCC()` : 二重頂点連結成分分解したときの，各成分を構成する辺の集合の列を返す．
  - $A\subset V$ が二重頂点連結成分：任意の $v \in A$ について，$A\backslash \{v\}$ は連結であり，かつ $A$ は極大．
  - $|A|=1$ のときの扱いに注意．`LL.BiCC().size()` は二重頂点連結成分から孤立点（$|A|=1$）の個数を引いたものと等しい（はず）．

### verify
- https://judge.u-aizu.ac.jp/onlinejudge/review.jsp?rid=9800159#1 (関節点)
- https://judge.u-aizu.ac.jp/onlinejudge/review.jsp?rid=9800161#1 (橋)
- https://judge.yosupo.jp/submission/245624 (Two-Edge-Connected Components)
- https://judge.yosupo.jp/submission/245622 (Biconnected Components)
