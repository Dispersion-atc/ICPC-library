---
title: LCP
documentation_of: //src/string/LCP.cpp
---

## 使い方
- `vi lcp = LCP(s,sa);` : LCP 配列を取得．`i` 番目の要素は `s[sa[i]..n), s[sa[i+1]..n)` の LCP(Longest Common Prefix) の長さ。
- `mississippi` -> `1 1 4 0 0 1 0 2 1 3`

### verify
- https://judge.yosupo.jp/submission/245849
- https://atcoder.jp/contests/abc213/submissions/60685479 (2024-12-13 disp, ABC213-F)
- https://atcoder.jp/contests/practice2/submissions/60685577 (2024-12-13 disp, ACLPC-I Number of Substrings)
