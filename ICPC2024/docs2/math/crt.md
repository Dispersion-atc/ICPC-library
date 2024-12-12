---
title: crt
documentation_of: //src/math/crt.cpp
---

## 使い方
- `extgcd(ll a, ll b, ll &x, ll &y)` : `ax + by = gcd(a, b)` を満たす `x, y` を格納する．`|x| + |y|` は最小化されるらしい
- `pair<ll, ll> crt(vll &r, vll &m)` : `x = r[i] (mod m[i])` を解く．解が存在しないなら `{-1, -1}`, 存在するなら `{x, lcm(m[1], m[2], ...)}` を返す．

### verify
- https://atcoder.jp/contests/abc286/submissions/59520591 (Guess The Number 2)
- https://atcoder.jp/contests/abc186/submissions/59521038 (Throne)
- https://yukicoder.me/submissions/1030911 (2024-12-12 disp, yukicoder 中華風 (Easy) )
