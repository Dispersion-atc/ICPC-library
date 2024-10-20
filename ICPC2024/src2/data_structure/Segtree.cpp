template <typename T>
struct segtree {
  using F = function<T(T, T)>;
  F op;
  const T e;

  int sz, N;
  vector<T> seg;

  // 初期化が不要のとき
  segtree(int n, const F& op, const T& e) : op(op), e(e) {
    sz = 1;
    N = n;
    while (sz < n) sz <<= 1;
    seg.assign(2 * sz, e);
  }

  // 初期化が必要なとき
  segtree(int n, vector<T> init, const F& op, const T& e) : op(op), e(e) {
    sz = 1;
    N = n;
    while (sz < n) sz <<= 1;
    seg.assign(2 * sz, e);
    rep(i, n) seg[i + sz] = init[i];
    for (int k = sz - 1; k > 0; k--) seg[k] = op(seg[2 * k], seg[2 * k + 1]);
  }

  void set(int k, T x) {
    k += sz;
    seg[k] = x;
    while (k >>= 1) {
      seg[k] = op(seg[2 * k], seg[2 * k + 1]);
    }
  }

  T query(int a, int b) {
    T L = e, R = e;
    for (a += sz, b += sz; a < b; a >>= 1, b >>= 1) {
      if (a & 1) L = op(L, seg[a++]);
      if (b & 1) R = op(seg[--b], R);
    }
    return op(L, R);
  }

  T get(int k) { return seg[k + sz]; }

  template <typename C>
  int find_sub(int a, T tmp, bool type, const C& check) {
    // max_right -> type == ture の分岐のみ必要
    // min_left -> type == false の分岐のみ必要
    while (a < sz) {
      if (type) {
        a = 2 * a;
        if (check(op(tmp, seg[a]))) {
          tmp = op(tmp, seg[a]);
          a += 1;
        }
      } else {
        a = 2 * a + 1;
        if (check(op(seg[a], tmp))) {
          tmp = op(seg[a], tmp);
          a -= 1;
        }
      }
    }
    return a + 1 - type - sz;
  }

  template <typename C>
  int max_right(int l, const C& check) {
    // f(op(a[l], a[l + 1], ..., a[r - 1])) = true となる最大の r
    // assert(0 <= l && l <= _n)
    // assert(f(e()))
    T L = e;
    l += sz;
    while (true) {
      while ((l & 1) == 0) l >>= 1;
      if (!check(op(L, seg[l]))) return find_sub(l, L, true, check);
      L = op(L, seg[l]);
      l++;
      if ((l & (-l)) == l) break;
    }
    return N;
  }

  template <typename C>
  int min_left(int r, const C& check) {
    // f(op(a[l], a[l + 1], ..., a[r - 1])) = true となる最小の l
    // assert(0 <= r && r <= _n)
    // assert(f(e()))
    r += sz;
    T R = e;
    while (true) {
      r--;
      while ((r > 1) && (r & 1)) r >>= 1;
      if (!check(op(seg[r], R))) return find_sub(r, R, false, check);
      R = op(seg[r], R);
      if ((r & (-r)) == r) break;
    }
    return 0;
  }
};