---
title: SWAG
documentation_of: //src/data-structure/SWAG.hpp
---

## 使い方
- 単位元が `e`, 演算が `op` であるようなモノイド `S` の列 $A$ に対して以下がならし $O(1)$ でできる
  - 末尾への要素の挿入
  - 先頭の要素の削除
  - $A$ 全体の集約値 $A_0\ op\ \ldots\ op\ A_{|A|-1}$ の取得
- `SWAG<S, op, e> swag;` で宣言する．`op` や `e` は acl-segtree と同じような関数
- $A$ の要素数が $0$ のときに pop すると壊れる

### verify
- https://judge.yosupo.jp/submission/253386
- https://judge.u-aizu.ac.jp/onlinejudge/review.jsp?rid=9983285 (2024-12-11 disp, AOJ DSL_3_D)
