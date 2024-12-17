template <typename T>
struct DisjointSparseTable {
  using F = function<T(T, T)>;
  F op;
  vector<vector<T>> st;
  vi lg;

  DisjointSparseTable(vector<T> &v, F op) : op(op) {
    int m = 0, n = v.size();
    while ((1 << m) <= n) m++;
    st.resize(m, vector<T>(n));
    rep(i, n) st[0][i] = v[i];
    rep2(i, 1, m) {
      int s = 1 << i;
      for (int j = 0; j < n; j += 2 * s) {
        int t = min(j + s, n);
        st[i][t - 1] = v[t - 1];
        for (int k = t - 2; k >= j; k--) st[i][k] = op(v[k], st[i][k + 1]);
        if (n <= t) break;
        st[i][t] = v[t];
        int r = min(t + s, n);
        rep2(k, t + 1, r) st[i][k] = op(st[i][k - 1], v[k]);
      }
    }
    lg.resize(1 << m);
    rep2(i, 2, 1 << m) lg[i] = lg[i / 2] + 1;
  }

  T query(int l, int r) {
    if (l >= --r) return st[0][l];
    int p = lg[l ^ r];
    return op(st[p][l], st[p][r]);
  }
};