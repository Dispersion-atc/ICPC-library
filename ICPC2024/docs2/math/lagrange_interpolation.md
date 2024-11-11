---
title: lagrange_interpolation
documentation_of: //src/math/lagrange_interpolation.cpp
---

## 使い方
- `ll lagrange_hokan(int n, vll y, ll k)` : $f(i)=y_i\ (i=0,1,\dots,n)$ を満たす $n$ 次多項式 $f$ に対して $f(k)$ を $O(n)$ で求める．階乗の逆元が必要．
- `vll naive_lagrange_hokan(int n, vll x, vll y)` : $f(x_i)=y_i (i=0,1,\ldots,n)$ を満たす $n+1$ 次多項式の係数を $O(n^2)$ で求める．


### verify
- https://atcoder.jp/contests/arc033/submissions/59694829 (見たことのない多項式)
- https://atcoder.jp/contests/abc208/submissions/59694826 (Cumulative Sum)
- https://atcoder.jp/contests/abc137/submissions/59694832 (係数全列挙)
