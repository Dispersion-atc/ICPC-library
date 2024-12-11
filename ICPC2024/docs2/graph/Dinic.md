---
title: Dinic
documentation_of: //src/graph/Dinic.hpp
---

## できること

最大流を Dinic 法を用いて求める. 

計算量 : $n, m$ をグラフの頂点数, 辺数, $F$ を最大流量として
- $O(n^2 m)$ time, $O(Fm)$ time
- 辺容量の平均値が $k$ のとき $O(k m^{3/2})$ time
- 辺容量の最大値が $k$ のとき $O(k n^{2/3})$ time
- 各頂点を通れるフロー量の平均値が $k$ 以下のとき $O(k \sqrt{n} m)$ time
- 無向基礎グラフにおける $s-t$ 最長路長を $l$ として $O(l^2 m)$ time

## 使い方

メンバ関数
- `Dinic<ft>(ll n)` : 頂点数 $n$ の空のグラフを宣言. 流量のクラスを `ft` とする. 

- `ll add_edge(ll from, ll to, ft cap)` : グラフに頂点 from から頂点 to へ流量上限 cap の辺を追加する. 何番目に追加した辺であるかを返す. 
- `ft flow(ll s, ll t, ft limit)` : 流量制限 limit をかけたうえで $s-t$ 間の最大流を求める. 第三引数を無視してもよい. 
- `vector<bool> min_cut(ll s)` : 頂点 $s$ から各頂点へ到達可能かを表す vector を返す. `flow(s, t)` の後に呼び出すことで $s-t$ カットが求まる. 

- `array<ll, 4> get_edge(ll i)` : 0-based index で $i$ 番目に追加した辺の状態を (from, to, cap, flow) の形で返す. 
- `vector<array<ll, 4>> edges()` : 全ての辺の状態を返す. 

### verify
- https://judge.u-aizu.ac.jp/onlinejudge/review.jsp?rid=9829916 (AOJ / Maximum Flow)
- https://judge.yosupo.jp/submission/247559 (Library Checker / Matching on Bipartite Graph)
- https://atcoder.jp/contests/practice2/submissions/60661027 (12/12 torii, ACLPC - Maxflow)