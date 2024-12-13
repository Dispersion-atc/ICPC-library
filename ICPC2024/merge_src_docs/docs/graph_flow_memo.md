### 関数まわり (Dinic の場合)
- `ft flow(ll s, ll t, ft limit)` : 流量制限 limit をかけたうえで $s-t$ 間の最大流を求める. 第三引数を無視してもよい. 
- `ll add_edge(ll from, ll to, ft cap)` : 返り値は 0-based index で何番目に追加した辺であるか. `get_edge(ll id)` で使う. 
- `array<ll, 4> get_edge(ll i)` : 0-based index で $i$ 番目に追加した辺の状態を (from, to, cap, flow) の形で返す. 
- `vector<array<ll, 4>> edges()` : 全ての辺の状態を返す. 

### 計算量まとめ
FordFulkerson : $n, m$ をグラフの頂点数, 辺数, $F$ を最大流量として
- $O(F(n+m))$ time

Dinic : $n, m$ をグラフの頂点数, 辺数, $F$ を最大流量として
- $O(n^2 m)$ time, $O(Fm)$ time
- 辺容量の平均値が $k$ のとき $O(k m^{3/2})$ time
- 辺容量の最大値が $k$ のとき $O(k n^{2/3})$ time
- 各頂点を通れるフロー量の平均値が $k$ 以下のとき $O(k \sqrt{n} m)$ time
- 無向基礎グラフにおける $s-t$ 最長路長を $l$ として $O(l^2 m)$ time

PrimalDual : $n, m$ をグラフの頂点数, 辺数, $F$ を最大流量として
- $O(Fm \log{n})$ time

Bflow : コスト正, 負の辺の流量和をそれぞれ $F, F'$ として
- $(F + F')m\log{n}$ time 
  - 負辺のコストが $10^9$ オーダーの場合, 通常の負辺除去ができないか検討すべき. 
