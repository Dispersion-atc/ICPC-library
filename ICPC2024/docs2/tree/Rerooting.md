---
title: Rerooting
documentation_of: //src/tree/Rerooting.cpp
---

## 概要
可換モノイドを `S` とする．以下のコードで実行する木 dp に対して，`dfs(0, -1), dfs(1, -1), ..., dfs(N - 1, -1)` をまとめて `O(n)` で取得できる．
```c++
S dfs(int v, int p){
  S res = e();
  for(auto [u, edge_index_from_u_to_v] : adjacent_vertices_of_v_except_p){
    res = merge(res, f(dfs(u, v), edge_index_from_u_to_v));
  }
  return g(res, v);
}
```
ただし `e` は `S` の単位元を返す関数，`f` は `(S, int) -> S` の関数（辺の情報を付加），`g` は `(S, int) -> S` の関数（頂点の情報を付加），`merge` は `(S, S) -> S` の関数．

Tree Path Composite Sum の例：
```c++
using S = pair<mint, int>;
vector<S> dp1, dp2, ans;
S e() { return {0, 0}; }
S f(S res, int i) { return {res.first * b[i] + res.second * c[i], res.second}; }
S g(S res, int v) { return {res.first + a[v], res.second + 1}; }
S merge(S a, S b) { return {a.first + b.first, a.second + b.second}; }
```

## 使い方
- 必要な情報はすべてグローバルに持つ．`n` や `dp1`, `dp2`, `ans`, `edge` など．
- `edge` には頂点番号と辺番号を pair で持たせる．
- `dp1` や `dp2` は `assign(n, e())` が必要．
- `dfs1(0, -1)` と `dfs2(0, -1)` をこの順に実行すると `ans` に答えが格納されている

### verify
- https://judge.yosupo.jp/submission/244782 (Tree Path Composite Sum)
- https://atcoder.jp/contests/dp/submissions/59117651 (EDPC - Subtree)
- https://atcoder.jp/contests/abc220/submissions/59117659 (Distance Sums 2)
- https://judge.u-aizu.ac.jp/onlinejudge/review.jsp?rid=10036986 (20224-12-21 disp, AUPC2016 day2-I)
