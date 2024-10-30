---
title: Eulerian
documentation_of: //src/graph/Eulerian.cpp
---

## 使い方
- `auto [vs, es] = eulerian(n, edges, true);` : オイラー路を取得する．第三引数は有向なら `true`, 無向なら `false`．`vs, es` にはオイラー路の頂点列および辺列が返ってくる．もしオイラー路が存在しない場合は `vs = {-1}, es = {}` になる

### verify
- https://judge.yosupo.jp/submission/245807 (Eulerian Trail (Undirected))
- https://judge.yosupo.jp/submission/245808 (Eulerian Trail (Directed))