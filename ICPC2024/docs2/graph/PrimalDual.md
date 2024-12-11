---
title: PrimalDual
documentation_of: //src/graph/PriamlDual.hpp
---

## できること

最小費用流を最短路反復で求める. 

計算量 : $n, m$ をグラフの頂点数, 辺数, $F$ を最大流量として
- $O(Fm \log{n})$ time

## 使い方

メンバ関数
- `PrimalDual<ft, ct>(ll n)` : 頂点数 $n$ の空のグラフを宣言. 流量, コストのクラスをそれぞれ `ft`, `ct` とする. 

- `ll add_edge(ll from, ll to, ft cap, ct cost)` : グラフに頂点 from から頂点 to への辺であって, 流量上限 cap 流量当たりのコスト cost の辺を追加する. 何番目に追加した辺であるかを返す. 
- `pair<ct, ft> min_cost_flow(ll s, ll t, ft limit)` : $s-t$ 間に流量 $limit$ 以下のフローを流せるだけ流すとき, 最大流量とコストの最小値を返す. 

- `array<ll, 5> get_edge(ll i)` : 0-based index で $i$ 番目に追加した辺の状態を (from, to, cap, flow, cost) の形で返す. 
- `vector<array<ll, 5>> edges()` : 全ての辺の状態を返す. 


### verify
- https://judge.u-aizu.ac.jp/onlinejudge/review.jsp?rid=9947788 (AOJ / Min Cost Flow)
- https://atcoder.jp/contests/practice2/submissions/60462106 (AtCoder / ALPC-E)
- https://atcoder.jp/contests/practice2/submissions/60661126 (12/12 torii, ACLPC / MinCostFlow)