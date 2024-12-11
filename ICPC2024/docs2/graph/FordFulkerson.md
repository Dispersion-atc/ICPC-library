---
title: FordFulkerson
documentation_of: //src/graph/FordFulkerson.hpp
---

## できること

最大流を Ford Fulkerson 法を用いて求める. 
Dinic よりは低速であるが, 記述量が少ない (50 行弱) 点がメリット. 

計算量 : $n, m$ をグラフの頂点数, 辺数, $F$ を最大流量として
- $O(F(n+m))$ time

## 使い方

メンバ関数
- `FordFulkerson<ft>(ll n)` : 頂点数 $n$ の空のグラフを宣言. 流量のクラスを `ft` とする. 

- `void add_edge(ll from, ll to, ft cap)` : グラフに頂点 from から頂点 to へ流量上限 cap の辺を追加する. 
- `ft flow(ll s, ll t, ft limit)` : 流量制限 limit をかけたうえで $s-t$ 間の最大流を求める. 第三引数を無視してもよい. 

### verify
- https://judge.u-aizu.ac.jp/onlinejudge/review.jsp?rid=9830909 (AOJ / Maximum Flow)
- https://judge.u-aizu.ac.jp/onlinejudge/review.jsp?rid=9989395#1 (12/12 torii, AOJ / Maximum Flow)