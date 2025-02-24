### segtree 系
- op や composition は `comp(F f, F g) == f(g(.))` を満たすように設計する
- op, comp は準同型写像でなければならない. つまり, `f(op(a, b)) = op(f(a), f(b))` を満たす必要がある. 
- 単位元 `id()` が陽に存在しない場合, 存在しない lazy の値を擬似的にフラグにするのが楽
----
- ラムダ式を使えるもの : SparseTable, segtree の二分探索のチェック関数
- hash 関数を自作するときは 2 べきの値が適切に分布するか確かめる

### 遅延セグ木チートシート

- 区間加算・区間最小値取得

```c++
using S = long long;
using F = long long;

const S INF = 8e18;

S op(S a, S b){ return std::min(a, b); }
S e(){ return INF; }
S mapping(F f, S x){ return f+x; }
F composition(F f, F g){ return f+g; }
F id(){ return 0; }
```

- 区間加算・区間和取得
```c++
struct S{
    long long value;
    int size;
};
using F = long long;

S op(S a, S b){ return {a.value+b.value, a.size+b.size}; }
S e(){ return {0, 0}; }
S mapping(F f, S x){ return {x.value + f*x.size, x.size}; }
F composition(F f, F g){ return f+g; }
F id(){ return 0; }
```

- 区間変更・区間最小値取得
```c++
using S = long long;
using F = long long;

const S INF = 8e18;
const F ID = 8e18;

S op(S a, S b){ return std::min(a, b); }
S e(){ return INF; }
S mapping(F f, S x){ return (f == ID ? x : f); }
F composition(F f, F g){ return (f == ID ? g : f); }
F id(){ return ID; }
```

- 区間変更・区間和取得
```c++
struct S{
    long long value;
    int size;
};
using F = long long;

const F ID = 8e18;

S op(S a, S b){ return {a.value+b.value, a.size+b.size}; }
S e(){ return {0, 0}; }
S mapping(F f, S x){
    if(f != ID) x.value = f*x.size;
    return x;
}
F composition(F f, F g){ return (f == ID ? g : f); }
F id(){ return ID; }
```