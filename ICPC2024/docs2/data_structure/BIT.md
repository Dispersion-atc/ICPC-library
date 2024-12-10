---
title: BIT
documentation_of: //src/data-structure/BIT.hpp
---

## できること
長さ $n$ の配列 `a` に対し, 一点加算 / 区間総和をともに $O(\log{n})$ で処理できる. 定数倍が非常に軽い. 

元の配列の差分を BIT に載せることで, 区間加算 / 一点取得も実現できる. 
これをやるときは `a[i] == fw.sum(0, i+1)` を意識するといい. 
- `a[lx, rx)` への区間加算を, `fw.add(lx, +w), fw.add(rx, -w)` に読み替える. 

## 使い方

メンバ関数
- `BIT(ll n)` : 長さ $n$ の fenwick tree の宣言. 0 で初期化. 

- `void add(ll x, ll val)` : `a[x] += val`. 
- `ll sum(ll x)` : `a[0, x)` の総和を返す.
- `ll sum(ll lx, ll rx)` : `a[lx, rx)` の総和を返す.

### verify
- https://judge.yosupo.jp/submission/247041 (Point Add Range Sum)
- https://atcoder.jp/contests/arc033/submissions/59756132 (K-th min)
- https://judge.yosupo.jp/submission/254161 (12/04 torii Point Add Range Sum)
- https://judge.yosupo.jp/submission/255116 (12/08 kari)
- https://judge.yosupo.jp/submission/255392 (2024-12-10 disp, Point Add Range Sum)
