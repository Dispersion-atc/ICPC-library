segtree 系
- op や composition は `comp(F f, F g) == f(g(.))` を満たすように設計する
- op, comp は準同型写像でなければならない. つまり, `f(op(a, b)) = op(f(a), f(b))` を満たす必要がある. 
- 単位元 `id()` が陽に存在しない場合, 存在しない lazy の値を擬似的にフラグにするのが楽

- ラムダ式を使えるもの : SparseTable, segtree の二分探索のチェック関数
- hash 関数を自作するときは 2 べきの値が適切に分布するか確かめる
