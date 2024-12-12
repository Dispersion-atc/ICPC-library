---
title: matrix
documentation_of: //src2/math/matrix.hpp
---

## 使い方
- `Gaussian_elimination(vvll &A, vvll &B)` : `(A B)` に対して掃き出し法を行う. 
- `Gaussian_elimination(vvll &A)` : `A` に対して掃き出し法を行う. 返り値は `A` の行列式. 
- `inverse(vvll A)` : `A` の逆行列を得る. 非存在の場合でも値が返って来るので注意.

### verify
- https://judge.yosupo.jp/submission/249847 (Determinant of Matrix)
- https://judge.yosupo.jp/submission/249846 (Inverse Matrix)
- https://judge.yosupo.jp/submission/255691 (Inverse Matrix,kari,12/12)
- https://judge.yosupo.jp/submission/255692 (Determinant of Matrixmkari,12/12)
- https://judge.yosupo.jp/submission/255700 (Inverse Matrix,kari,12/12)
- https://judge.yosupo.jp/submission/255699 (System of Linear Equations,kari,12/12)
- https://atcoder.jp/contests/jsc2021/submissions/60680867 (2024-12-13 disp, 行列木定理)
- https://judge.yosupo.jp/submission/255785 (12/13 torii, System of Linear Equations)
- https://judge.yosupo.jp/submission/255786 (12/13 torii, Determinant of Matrix)
- https://judge.yosupo.jp/submission/255788 (12/13 torii, Inverse Matrix)
