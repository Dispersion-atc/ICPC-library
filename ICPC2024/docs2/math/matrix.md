---
title: matrix
documentation_of: //src2/math/matrix.hpp
---

## 使い方
- `Gaussian_elimination(vvll &A, vvll &B)` : `(A B)` に対して掃き出し法を行う. 
- `Gaussian_elimination(vvll &A)` : `A` に対して掃き出し法を行う. 返り値は `A` の行列式. 
- `inverse(vvll A)` : `A` の逆行列を得る. 非存在の場合でも値が返って来るので注意.


### 行列木定理
$n$ 頂点無向グラフ $G$ に対して， $n\times n$ ラプラシアン行列 $L=(l_{i,j})$ は以下で定義される
- $i=j$ なら $l_{i,j}$ は頂点 $i$ の次数， $i\neq j$ なら $l_{i,j}$ は頂点 $i$ と頂点 $j$ の間の本数 $\times (-1)$

$G$ の全域木の個数は，ラプラシアン行列の任意の余因子（任意の $i$ 行 $j$ 列を除いた $(n-1)\times (n-1)$ 行列の行列式に $(-1)^{i+j}$ をかけたもの）に等しい．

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
