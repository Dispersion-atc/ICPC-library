---
title: bitwise_convolution
documentation_of: //src/convolution/bitwise_convolution.cpp
---

## 使い方
- 長さが等しく $2$ 冪の列 $a,b$ に対して． $c_k=\displaystyle \sum_{i\ op\ j = k}a[i]\times b[j]$ として列 $c$ を求める．$op$ は `bitwise xor/or/and`

### verify
- https://judge.yosupo.jp/submission/246757 (Bitwise Xor Convolution)
- https://judge.yosupo.jp/submission/246758 (Bitwise And Convolution)