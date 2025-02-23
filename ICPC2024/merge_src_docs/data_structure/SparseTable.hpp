/*
- `SparseTable<int> st(a, op)` : 初期化．(a は配列，op は演算)
- Range Min Query なら `int op(int a, int b) { return min(a, b); }`
- l == r のクエリができないことに注意 !!!
*/
template<typename T>
struct SparseTable {
  using F = function<T(T, T)>;
  F op;
  vector<vector<T>> st;
  vi lookup;

  SparseTable(const vector<T> &v, const F &op) : op(op) {
    int n = v.size();
    int b = 0;
    while((1 << b) <= n) b++;
    st.assign(b, vector<T>(n));
    rep(i, n) st[0][i] = v[i];

    for(int i = 1; i < b; i++) {
      for(int j = 0; j + (1 << i) <= n; j++) {
        st[i][j] = op(st[i - 1][j], st[i - 1][j + (1 << (i - 1))]);
      }
    }
    lookup.resize(n + 1);
    for(int i = 2; i < lookup.size(); i++) { lookup[i] = lookup[i >> 1] + 1; }
  }

  T query(int l, int r) const {
    int b = lookup[r - l];
    return op(st[b][l], st[b][r - (1 << b)]);
  }
};