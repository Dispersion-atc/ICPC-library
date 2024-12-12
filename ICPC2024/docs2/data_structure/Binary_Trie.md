---
title: Binary_Trie
documentation_of: //src2/data-structure/Binary_Trie.hpp
---

## できること

## 使い方


- `Binary_Trie B` : 空のBinary_Trieを生やす 

- `insert(num)`: numを一つ挿入. `O(log(N))`
- `erase(num)`: numがあれば一つ削除 `O(log(N))`
- `search(num)`: numがあるか判定 `O(log(N))`
- `small_num(num,x)`: d XOR num <x となる dの個数 `O(log(N))`
- `XOR_min(x)`: min(d XOR x) を求める
- `K_thsmall(ll K)`: K番目に小さい値を返す。存在しなければ-1e18 

### verify
- https://yukicoder.me/submissions/1030493 (small_num)
- https://judge.yosupo.jp/submission/255114 (XOR min)
- https://atcoder.jp/contests/arc033/submissions/60583541 (K_thsmall)
- https://judge.yosupo.jp/submission/255686 (XOR min,12/12,kari)
- https://atcoder.jp/contests/arc033/submissions/60661945 (K_thsmall,12/12,kari)
- https://judge.yosupo.jp/submission/255783 (12/12 torii, Set Xor-Min)