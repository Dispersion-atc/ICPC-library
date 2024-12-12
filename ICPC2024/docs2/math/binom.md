---
title: binom
documentation_of: //src/math/binom.cpp
---

## 使い方
- `len` を指定したうえで `precalc()` でテーブルを前計算．`len <= mod` である必要がある
- `binom(n, k)` は `n < len` を満たす必要がある
- `mod` が固定のときは `constexpr ll mod = 998244353;` のようにする
- `a < len` に対して $O(1)$ で逆元が求められる．

### verify
- https://judge.yosupo.jp/submission/248464 (Binomial Coefficient (Prime Mod))
- https://atcoder.jp/contests/abc021/submissions/60665467 (2024-12-12 disp, ABC021-D)
