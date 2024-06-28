---
title: ext/rope
documentation_of: //src/data-structure/FastSet.hpp
---

## 参考資料など
- [Hatena Blog / Joe](https://xuzijian629.hatenablog.com/entry/2019/09/09/012207)
- [Geeks for Geeks](https://www.geeksforgeeks.org/stl-ropes-in-c/)

## 何ができるか？

配列に対して以下の操作を O(log(n)) time で実行可能
- ランダムアクセス
- 任意箇所への要素の挿入
- 任意箇所の要素の削除

## 使い方

事前準備
```cpp
#include <ext/rope>
using namespace __gnu_cxx;
```

- `rope< T >` ： 型 T の rope を宣言する
    - char 型の場合、`rope< char > rop = "abcde";` で初期化できる

- `void pop_front()` : 先頭要素の削除
- `void pop_back()` ： 末尾要素の削除
- `void push_front(T hoge)` : 先頭に要素 hoge を追加
- `void push_back(T hoge)` : 末尾に要素 hoge を追加

- `void insert(int x, rope<T> r1)` : (0-based index で) x 番目の要素の**前**に r1 を挿入する
- `void erase(int x, int len)` : x 番目から len 個の要素を削除する
- `rope<T> substr(int x, int len)` : rope[x : x + len) を新たな rope として返す
- `void replace(int x, int len, rope<T> r1)` : rope[x : x + len) を r1 に置き換える
- `+` : 二つの rope を + で結合できる

- `size_t size()` ： rope に含まれる要素数を返す
- `mutable_begin()` : rope の先頭のイテレータを返す
- `mutable_end()` : rope の末尾のイテレータを返す



- `ll next(ll i)`：$i$ を超える最小の要素を求める
    - std::set における `A.upper_bound(i)` に相当
    - std::bitset における `A._Find_next(i)` に相当
- `ll prev(ll i)`：$i$ より小さい最大の要素を求める
    - std::set における `prev(A.lower_bound(i))` に相当

