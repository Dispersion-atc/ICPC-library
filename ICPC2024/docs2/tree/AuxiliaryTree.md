---
title: AuxiliaryTree
documentation_of: //src/tree/AuxiliaryTree.cpp
---

## 使い方
- 指定された頂点たちの最小共通祖先関係を保って木を圧縮してできる補助的な木
  - https://noshi91.github.io/algorithm-encyclopedia/auxiliary-tree
- `AuxiliaryTree T(n, edge, 0);` で初期化
- 頂点列 `vector<int> vs` に対して `int r = T.query(vs);` で補助的な木の根が返る．`vector<int> T.G[v]` にその補助的な木に含まれる頂点の子が格納されている．

### verify
- https://atcoder.jp/contests/typical90/submissions/60261561 (Tenkei90 - Preserve Connectivity)