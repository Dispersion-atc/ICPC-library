---
title: DoublingLCA
documentation_of: //src/tree/DoublingLCA.cpp
---

## 使い方

- `LCA lca(N, G, root);`: 初期化．`N` は頂点数，`G` は隣接頂点リスト ，`root` は根
- `lca.up(v, d)` : 頂点 $v$ の $d$ 個上の祖先
- `lca.jump(u, v, i)` : 頂点 $u$ から $v$ のパス上の頂点列を $V_0, \ldots, V_k$ としたとき， $V_i$ を返す． $i>k$ なら $-1$ 

### verify
- https://judge.yosupo.jp/submission/244457 (LCA)
- https://judge.yosupo.jp/submission/244456 (Jump on Tree)
- https://judge.u-aizu.ac.jp/onlinejudge/review.jsp?rid=10001180 (2024-12-13 disp, AOJ GRL_5_C)
- https://atcoder.jp/contests/abc014/submissions/60697381 (2024-12-13 disp, ABC014-D)
