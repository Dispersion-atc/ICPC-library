/*
基本的には acl と同じ. 二分探索だけ異なる.  

(二分探索のやり方)
```
auto check = [&](int val) -> bool { return val < v; };
int r = seg.max_right(l, check);
```
*/

// template <class S, auto op, auto e>
template <class S, S (*op)(S, S), S (*e)()>
struct segtree {
  int sz, N;
  vector<S> d;

  segtree() : segtree(0) {}                       // 必要に応じて
  segtree(int n) : segtree(vector<S>(n, e())) {}  // 必要に応じて
  segtree(vector<S>& v) {
    sz = 1;
    N = v.size();
    while (sz < N) sz <<= 1;
    d.assign(2 * sz, e());
    rep(i, N) d[i + sz] = v[i];
    for (int k = sz - 1; k > 0; k--) d[k] = op(d[2 * k], d[2 * k + 1]);
  }

  void set(int k, S x) {
    k += sz;
    d[k] = x;
    while (k >>= 1) {
      d[k] = op(d[2 * k], d[2 * k + 1]);
    }
  }

  S prod(int l, int r) {
    S sml = e(), smr = e();
    for (l += sz, r += sz; l < r; l >>= 1, r >>= 1) {
      if (l & 1) sml = op(sml, d[l++]);
      if (r & 1) smr = op(d[--r], smr);
    }
    return op(sml, smr);
  }

  S get(int k) { return d[k + sz]; }  // 必要に応じて

  template <typename C>
  int max_right(int l, const C& check) {
    // check(op(a[l], a[l + 1], ..., a[r - 1])) = true となる最大の r
    if (l == N) return N;
    l += sz;
    S sm = e();
    do {
      while (l % 2 == 0) l >>= 1;
      if (!check(op(sm, d[l]))) {
        while (l < sz) {
          l = 2 * l;
          if (check(op(sm, d[l]))) {
            sm = op(sm, d[l]);
            l++;
          }
        }
        return l - sz;
      }
      sm = op(sm, d[l]);
      l++;
    } while ((l & -l) != l);
    return N;
  }

  template <typename C>
  int min_left(int r, const C& check) {
    // f(op(a[l], a[l + 1], ..., a[r - 1])) = true となる最小の l
    if (r == 0) return 0;
    r += sz;
    S sm = e();
    do {
      r--;
      while (r > 1 && (r % 2)) r >>= 1;
      if (!check(op(d[r], sm))) {
        while (r < sz) {
          r = 2 * r + 1;
          if (check(op(d[r], sm))) {
            sm = op(d[r], sm);
            r--;
          }
        }
        return r + 1 - sz;
      }
      sm = op(d[r], sm);
    } while ((r & -r) != r);
    return 0;
  }
};