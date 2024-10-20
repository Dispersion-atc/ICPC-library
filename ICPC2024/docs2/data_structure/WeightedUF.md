---
title: WeightedUF
documentation_of: //src/data-structure/WeightedUF.cpp
---

## 使い方

- `WeightedUF<ll> uf(N)` : 初期化
- `merge(u, v, x)` : $A[u]-A[v]=x$ とする．過去の情報と矛盾があるなら `false`，ないなら `true` が返ってくる
- `diff(u, v)` : $A[v] - A[u]$ を返す．過去の情報から定まらない場合 assert が起きる

verify: https://judge.yosupo.jp/submission/243831