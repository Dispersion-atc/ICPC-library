### 使い方
- $n$ 個の bool 値 $x_0,x_1,\dots,x_{n-1}$ が，与えられた「$x_i=f$ または $x_j=g$ を満たさなければならない」という形式の条件をすべて満たすことができるか？
- `two_sat ts(int n)` ：初期化
- `ts.add_clause(int i, int f, int j, int g)` ：条件式を追加
- `vector<int> ts.calc()` ：条件式を満たすものを計算．存在するならそのような長さ $n$ の 01 列の一例を返す．存在しないなら空の配列を返す. 
----
`atmost_one(vector<int> vec)` vec の中の高々 1 つが真、の表現方法 : 
vec = [a, b, c, d] とする. 仮想の頂点 [x, y, z, w] を立てたうえで
- (-a or x)
- (-b or y), (-b or -x), (-x or y)
- (-c or z), (-c or -y), (-y or z)
- (-d or w), (-d or -z), (-z or w)
というクローズを追加する. 
解が存在する場合, $0 \leq x \leq y \leq z \leq w \leq 1$ を満たし, 最初の 1 に対応する変数が真になっている. 
----
Horn SAT : SAT のうち肯定リテラルが高々 1 つのもの, の解き方
- (-a or -b or c), (d), (-d or e), (-e or -f or -g or -h) みたいなタイプ
- 確実に true にする変数のみ 1, それ以外は 0, としたときに条件を満たしているかチェックするだけ. 上の例でいえば d, e だけ 1 にする. 
