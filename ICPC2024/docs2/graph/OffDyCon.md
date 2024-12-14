---
title: Dinic
documentation_of: //src2/graph/OffDyCon.hpp
---

## できること
グラフ上における辺の削除・追加・2 点の連結判定クエリを, オフラインで $O(Q log(Q) log(N))$ time で処理する. 

## メンバ関数
- `OfflineDynamicConnectivity(int N, int Q)` : 頂点数 $N$ のグラフ, $Q$ 個のクエリで初期化
- `insert(int idx, int s, int t)` : 時刻 idx に辺 s-t を追加する
- `erase(int idx, int s, int t)` : 時刻 idx に辺 s-t を削除する
- `build()` : 追加・削除クエリを与えたのちに呼び出す
- `run(function<void(int)> f)` : build() 後に呼び出すことで, 各時刻 $t \in [0, Q)$ について f(t) が呼び出される

### verify
- https://judge.u-aizu.ac.jp/onlinejudge/review.jsp?rid=10005104 (2024-12-15 disp, JAG2010 SC Day3-D)
