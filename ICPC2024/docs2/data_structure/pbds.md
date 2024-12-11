---
title: ext/rope
documentation_of: //src2/data-structure/pbds.hpp
---

## 参考資料など
- [Hatena Blog / Joe](https://xuzijian629.hatenablog.com/entry/2018/12/01/000010)
- [Hatena Blog / hogloid](https://hogloid.hatenablog.com/entry/2014/09/23/132440)

## 何ができるか？
tree
- set + k 番目に小さい値の取得

hash_table
- 高速な unordered_map

## 使い方
事前準備
```cpp
#include<ext/pb_ds/assoc_container.hpp>
#include<ext/pb_ds/tree_policy.hpp>
#include<ext/pb_ds/tag_and_trait.hpp>
using namespace __gnu_pbds;
```

- `tree< T , null_type, less< T >, rb_tree_tag, tree_order_statistics_node_update>` : 
  型 T の tree を宣言する. 内部の木を splay tree にしたいときは第 4 引数を `splay_tree_tag` にする
    - set と同様, 同じ要素は複数保持できない点に注意

- `void insert(T hoge)` : 要素 hoge を挿入
- `void erase(T hoge)` : 要素 hoge を削除
- `iterator find_by_order(int k)` : (0-based index で) $k$ 番目の要素のイテレータを返す
- `size_t order_of_key(T x)` : $x$ 未満の要素の個数を返す
  - set の `distance(st.begin(), st.lower_bound(x))` に対応
  
- `iterator lower_bound(T x)` : $x$ 以上の最小の要素へのイテレータを返す
- `iterator upper_bound(T x)` : $x$ より大きい最小の要素へのイテレータを返す

----

- `gp_hash_table<key_type, value_type, hash<key_type>(size_t)>` : 
  高速な hash table を宣言する. 使い方は unordered_map とほぼ同じらしい

LC での速度差 (Hash パートが律速かもしれないけど)
- gp_hash_talbe : 291ms
- unordered_map : 386ms

### verify
- https://judge.yosupo.jp/submission/249801 (Library Checker / Ordered Set)
- https://judge.yosupo.jp/submission/249830 (Library Checker / Associative Array : TLE(hash が悪い))
- https://judge.yosupo.jp/submission/255543 (2024-12-11 disp, Library Checker / Associative Array : AC)
- https://judge.yosupo.jp/submission/255663 (2024/12/11 torii, Ordered Set)