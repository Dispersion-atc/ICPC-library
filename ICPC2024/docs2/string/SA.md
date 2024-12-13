---
title: SA
documentation_of: //src/string/SA.cpp
---

## 使い方
- `vector<int> SA(string s)`, `vector<int> SA(vector<int> s)` : $O(N\log N)$．bucket sort に直すことで速くできる
- `vector<int> fast_SA(string s)` : $O(N)$ 
- `vector<int> sa_is(vector<int>s, int upper)` : $O(N+\mathrm{upper})$．$0\leq s[i]\leq \mathrm{upper}$ を満たす必要がある．
- `mississippi` -> `10 7 4 1 0 9 8 6 3 5 2`
- 速度比較（string の場合）

|   N   | 1e5 | 2e5 | 5e5 | 1e6 | 2e6 |
| - | - | - | - | - | - |
| SA / SA_fast | 4.02 | 5.26 | 6.29 | 7.02 | 7.19 |
| SA (bucket sort) / SA_fast | 2.44 | 3.59 | 4.83 | 5.03 | 6.07 |


### verify
- https://judge.yosupo.jp/submission/245843 (fase SA)
- https://judge.yosupo.jp/submission/245842 (SA)
- https://judge.yosupo.jp/submission/254689 (2024/12/06 https://judge.yosupo.jp/submission/254689)
- https://atcoder.jp/contests/abc213/submissions/60685479 (2024-12-13 disp, ABC213-F)
- https://atcoder.jp/contests/practice2/submissions/60685577 (2024-12-13 disp, ACLPC-I Number of Substrings)
