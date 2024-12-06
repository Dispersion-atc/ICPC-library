---
title: WeightedUF
documentation_of: //src/graph/Bipartite_Matching.cpp
---

## 使い方

- `vector<pair<int, int>> matching = Bipartite_Mathing(L, R, edges);` : 最大マッチングの取得．$L,R$ はそれぞれの頂点数

### verify
- https://judge.yosupo.jp/submission/243842
(shuffle しないとやばいケースがあるらしい．https://github.com/yosupo06/library-checker-problems/issues/1124)
- https://judge.yosupo.jp/submission/254671 (2024/12/06 Matching on Bipartite Graph)