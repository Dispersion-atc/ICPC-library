---
title: monge
documentation_of: //src/misc/monge.cpp
---

## 使い方
- `pair<ll, T> golden_section_search(const function<T(ll)> &f, ll min, ll max)` : `[min, max]` （閉区間）で関数 `f` を黄金探索して最小値（or 最大値）を求める．三分探索より定数倍が割と良い．
  - 整数で三分探索する際は，`L` は `min - 1` 以下，`R` は `max + 1` 以上にする．
- `vector<T> monge_shortest_path(int N, const function<T(int, int)> &f)` : 辺コストが monge である DAG の 0 - i 最短路を求める．`from -> to` の辺コストを `f(from, to)` として取得できるようにしておく．
  - 行列 $A$ が monge であるとは，$i_1\leq i_2, j_1\leq j_2$ に対して $A_{i_1,j_1}+A_{i_2,j_2}\leq A_{i_1,j_2}+A_{i_2,j_1}$ が成り立つこと．
- `ll monge_d_edge_shortest_path(int N, int D, ll upper, const function<ll(int, int)> &f)` : 辺コストが monge である DAG の D 辺 0-N 最短路．`from -> to` の辺コストを `f(from, to)` として取得できるようにしておく．`upper` : max abs(辺数を 1 増減させたときのコストの変化)．


### verify
- https://atcoder.jp/contests/tupc2022/submissions/59768313 (TUPC2022 K - Lebesgue Integral)
- https://atcoder.jp/contests/typical90/submissions/59768562 (tenkei90 053 - Discrete Dowsing)