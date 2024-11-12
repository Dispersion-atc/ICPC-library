---
title: berlekamp_massey
documentation_of: //src/convolution/berlekamp_massey.cpp
---

## 使い方
- 数列 $A$ に対して，$A_i=\displaystyle \sum_{j=1}^d C_jA_{i-j} (|C|\leq i\leq N)$ を満たす長さが最小の $C$ を返す．
- BMBM 法
```c++
vll C = berlekamp_massey(A);
int d = C.size();
return kth_term_of_linearly_recurrent_sequence(d, K, A, C);
```

### verify
- https://judge.yosupo.jp/submission/248844 (Find Linear Recurrence)
