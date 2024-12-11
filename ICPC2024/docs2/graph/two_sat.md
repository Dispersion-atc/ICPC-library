---
title: 2 sat
documentation_of: //src/graph/two_sat.cpp
---

## 使い方
- $n$ 個の bool 値 $x_0,x_1,\dots,x_{n-1}$ が，与えられた「$x_i=f$ または $x_j=g$ を満たさなければならない」という形式の条件をすべて満たすことができるか？
- `two_sat ts(int n)` ：初期化
- `ts.add_clause(int i, int f, int j, int g)` ：条件式を追加
- `vector<int> ts.calc()` ：条件式を満たすものを計算．存在するならそのような長さ $n$ の 01 列の一例を返す．存在しないなら空の配列を返す．

### verify
- https://atcoder.jp/contests/practice2/submissions/59718890 (ACLPC - Two SAT)
- https://judge.yosupo.jp/submission/248813 (LC - 2 Sat)
- https://atcoder.jp/contests/practice2/submissions/60624771 (ACLPC - Two SAT, kari, 12/10)
- https://codeforces.com/contest/776/submission/296044281 (2024-12-12 disp, CF 776-D)
