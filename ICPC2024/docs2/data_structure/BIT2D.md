---
title: BIT
documentation_of: //src/data-structure/BIT2D.cpp
---

## できること
サイズ $h \times w$ の $2$ 次元配列 `a` に対し, 一点加算 / 矩形総和をともに $O(\log{n})$ で処理できる. 定数倍が非常に軽い. 

## 使い方

メンバ関数
- `BIT2D(ll h, ll w)` : サイズ $h \times w$ の fenwick tree の宣言. 0 で初期化. 

- `void add(ll x, ll val)` : `a[x] += val`. 
- `ll sum(ll x, ll y)` : `a[0, x)[0, y)` の総和を返す.
- `ll sum(ll lx, ll ly, ll rx, ll ry)` : `a[lx, rx)[ly, ry)` の総和を返す.

### verify
- https://judge.u-aizu.ac.jp/onlinejudge/review.jsp?rid=9825994#1 (AOJ / DSL_5_B)
- https://judge.u-aizu.ac.jp/onlinejudge/review.jsp?rid=9931284#1 (12/04 torii AOJ / DSL_5_B)
