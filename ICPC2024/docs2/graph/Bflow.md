---
title: Dinic
documentation_of: //src2/graph/Bflow.hpp
---

## できること

最小費用循環流を解くためのライブラリ. 
最小流量制限・コスト負の辺を許容する. 

コスト正, 負の辺の流量和をそれぞれ $F, F'$ としたとき, 時間計算量が $(F + F')m\log{n}$ である点に注意. 
特に, 負辺のコストが $10^9$ オーダーの場合, 通常の負辺除去ができないか検討すべき. 

## 使い方

メンバ関数
- `Bflow<ft, ct, PrimalDual>(ll n)` : 頂点数 $n+2$ の空のグラフを宣言. 

- `void add_edge(ll from, ll to, ft low, ft high, ct cost)` : グラフに頂点 from から頂点 to への辺であって, 流量制限 $[low, high]$ コスト $cost$ の辺を追加する. 
- `void add_flow(ll s, ll t, ft f)` : 頂点 $s$ から $t$ に向かう流量 $f$ のフローを流すと仮定する.  
- `pair<ll, ct> calc_min_cost()` : 最小費用循環流を求める. 返り値の first が $0$ であれば実行不可能 `Infeasible` , $1$ であれば実行可能 `Feasible` を表す. 

### verify
- https://atcoder.jp/contests/abc231/submissions/60483610 (ABC231-H / 最小流量制限)
