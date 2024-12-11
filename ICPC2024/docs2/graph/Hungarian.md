---
title: Hungarian
documentation_of: //src/graph/Hungarian.cpp
---

## 使い方
- $N\times N$ 行列 $A$ がある．$\sum_{i=0}^{N-1}A[i][P[i]]$ を最小化する順列 $P$ を返す
- `vector<int> P = hungarian(A);`
- 最大化したい場合は各要素を $-1$ 倍する

### verify
- https://judge.yosupo.jp/submission/244390
- https://judge.u-aizu.ac.jp/onlinejudge/review.jsp?rid=9988471 (2024-12-11 disp, ICPC Domestic 2009-E)
