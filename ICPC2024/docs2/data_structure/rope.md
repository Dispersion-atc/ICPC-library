---
title: ext/rope
documentation_of: //src2/data-structure/rope.hpp
---

## 参考資料など
- [Hatena Blog / Joe](https://xuzijian629.hatenablog.com/entry/2019/09/09/012207)
- [Geeks for Geeks](https://www.geeksforgeeks.org/stl-ropes-in-c/)
- [boost documentation](https://www.boost.org/sgi/stl/Rope.html)

## できること
配列に対して以下の操作を $O(\log{n})$ time で実行可能
- ランダムアクセス
- 任意箇所への要素の挿入
- 任意箇所の要素の削除

## 使い方
事前準備
```cpp
#include <ext/rope>
using namespace __gnu_cxx;
```

メンバ関数
- `rope< T >` ： 型 T の rope を宣言する
    - char 型の場合、`rope< char > rop = "abcde";` で初期化できる

- `void pop_front()` : 先頭要素の削除
- `void pop_back()` ： 末尾要素の削除
- `void push_front(T hoge)` : 先頭に要素 hoge を追加
- `void push_back(T hoge)` : 末尾に要素 hoge を追加

- `void insert(int x, rope<T> r1)` : (0-based index で) x 番目の要素の**前**に r1 を挿入する
  - x 番目の要素が `r1.front()` になるようにする
- `void erase(int x, int len)` : x 番目から len 個の要素を削除する
- `rope<T> substr(int x, int len)` : `rope[x : x + len)` を新たな rope として返す
- `void replace(int x, int len, rope<T> r1)` : `rope[x : x + len)` を r1 に置き換える
- `+, +=` : 二つの rope を結合する

- `T operator[](size_t n)` : rope の x 番目の要素を返す. swap とかはできない. 
- `T front()` : 先頭要素を返す
- `T back()` : 末尾要素を返す
- `size_t size()` ： rope に含まれる要素数を返す
- `mutable_begin()` : rope の先頭のイテレータを返す
- `mutable_end()` : rope の末尾のイテレータを返す
- イテレータは `itr++; itr--;` で移動可能

### verify
- https://atcoder.jp/contests/typical90/submissions/60645627 (2024-12-11 disp, typical90-044)
