---
title: CentroidDecomposition
documentation_of: //src/tree/CentroidDecomposition.cpp
---

## 使い方

- 重心分解の過程を表す木において，根からの深さが `CD.dep` に，親が `CD.par` に記録される．`v` が根なら `CD.par[v] = -1`
- 頂点 `c` を通るパスの処理をする際の探索範囲：`c` を始点として BFS/DFS したときに `CD.dep[c] < CD.dep[v]` を満たす範囲

- https://atcoder.jp/contests/abc359/submissions/59193491 (Sum of Tree Distance)
- https://judge.yosupo.jp/submission/245065 (Frequency Table of Tree Distance)
- https://yukicoder.me/submissions/1023151 (yukicoder - No.1002 Twotone)
- https://judge.yosupo.jp/submission/254679 (2024/12/06 Frequency Table of Tree Distance)