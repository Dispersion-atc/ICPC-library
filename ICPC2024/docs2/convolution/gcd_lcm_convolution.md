---
title: gcd_lcm_convolution
documentation_of: //src/convolution/gcd_lcm_convolution.cpp
---

## 使い方
- `gcd convolution` : 長さ $N+1$ の列 $a=(a_0,\ldots,a_N),b=(b_0,\ldots,b_N)$ に対して $c_k=\displaystyle \sum_{\gcd(i,j)=k}a_ib_j$ で定まる列 $c$ を返す．$a_0,b_0,c_0$ は何にも影響しない．
- `lcm convolution` : 長さ $N+1$ の列 $a=(a_0,\ldots,a_N),b=(b_0,\ldots,b_N)$ に対して $c_k=\displaystyle \sum_{\mathrm{lcm}(i,j)=k}a_ib_j$ で定まる列 $c$ を返す．$a_0,b_0,c_0$ は何にも影響しない．
- あらかじめ `vector<ll> primes` に $N$ 以下の素数を昇順に列挙しておく．

### verify
- https://judge.yosupo.jp/submission/247084 (Gcd Convolution)
- https://judge.yosupo.jp/submission/247085 (Lcm Convolution)