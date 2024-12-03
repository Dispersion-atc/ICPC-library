/*
- 単位元が `e`, 演算が `op` であるようなモノイド `S` の列 $A$ に対して以下がならし $O(1)$ でできる
  - 末尾への要素の挿入 (push)
  - 先頭の要素の削除 (pop)
  - $A$ 全体の集約値 $A_0\ op\ \ldots\ op\ A_{|A|-1}$ の取得 (query)
- `SWAG<S, op, e> swag;` で宣言する．`op` や `e` は acl-segtree と同じような関数
- $A$ の要素数が $0$ のときに pop すると壊れる
*/

template<class T, T (*op)(T, T), T (*e)()>
struct SWAG {
  vector<T> a0, a1, r0, r1;
  T f0 = e(), f1 = e();

  void push_s0(const T &x) {
    a0.push_back(x);
    r0.push_back(f0 = op(x, f0));
  }
  void push_s1(const T &x) {
    a1.push_back(x);
    r1.push_back(f1 = op(f1, x));
  }
  void recalc() {
    while(!a1.empty()) {
      push_s0(a1.back());
      a1.pop_back();
    }
    r1.clear();
    f1 = e();
  }

  void push(const T &x) {
    if(a0.empty()) {
      push_s0(x);
      recalc();
    }
    else { push_s1(x); }
  }
  void pop() {
    if(a0.empty()) recalc();
    a0.pop_back();
    r0.pop_back();
    f0 = r0.empty() ? e() : r0.back();
  }
  T query() { return op(f0, f1); }
};