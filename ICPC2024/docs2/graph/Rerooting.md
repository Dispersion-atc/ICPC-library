---
title: Rerooting
documentation_of: //src/graph/Rerooting.cpp
---

## 概要
可換モノイドを `S` とする．以下のコードで実行できる木 dp に対して，`dfs(0, -1), dfs(1, -1), ..., dfs(N - 1, -1)` を高速に取得できる．
```c++
S dfs(int v, int p){
  S res = e();
  for(auto [u, edge_id] : adjacent_vertices_of_v_except_p){
    res = merge(res, f(dfs(u, v), v, edge_id));
  }
  return g(res, v);
}
```
ただし `e` は `S` の単位元を返す関数，`f` は `(S, int, int) -> S` の関数，`g` は `(S, int) -> int` の関数，`merge` は `(S, S) -> S` の関数．

Tree Path Composite Sum の例：
```c++
using S = pair<mint, int>;
vector<S> dp1, dp2, ans;
S e() { return {0, 0}; }
S f(S res, int v, int i) {
  mint res0 = res.first * b[i] + res.second * c[i];
  return {res0, res.second};
}
S g(S res, int v) { return {res.first + a[v], res.second + 1}; }
S merge(S a, S b) { return {a.first + b.first, a.second + b.second}; }
```

## 使い方
- 必要な情報はすべてグローバルに持つ．`n` や `dp1`, `dp2`, `ans`, `edge` など．
- `edge` には頂点番号と辺番号を pair で持たせる．
- `dp1` や `dp2` は `assign(n, e())` が必要．
- `dfs1(0, -1)` と `dfs2(0, -1)` を実行すると `ans` に答えが格納されている

### verify
- https://judge.yosupo.jp/submission/244770 (Tree Path Composite Sum)
- https://atcoder.jp/contests/dp/submissions/59116506 (EDPC - Subtree)
- https://atcoder.jp/contests/abc220/submissions/59117016 (Distance Sums 2)

