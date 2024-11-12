---
title: bostan_mori
documentation_of: //src/convolution/bostan_mori.cpp
---

- `ll bostan_mori(vll P, vll Q, ll K)` : $[x^K]P(x)/Q(x)$ を求める．$P$ の次数は $Q$ の次数より $1$ 小さい．畳み込みの計算量を $f(N)$ として計算量 $O(f(N)\log K)$
- `ll kth_term_of_linearly_recurrent_sequence(int d, ll K, vll A, vll C)` : $d$ 項間線形漸化式の $K$ 項目を求める．$A=(A_0,\dots,A_{d-1}),C=(C_1,\dots,C_d)$ に対して，$A_i=\displaystyle\sum_{j=1}^d C_jA_{i-j}, i\geq d$ を満たす数列 $A$ の $A_K$ を求める．

### verify
- https://judge.yosupo.jp/submission/248830 (Kth term of Linearly Recurrent Sequence)