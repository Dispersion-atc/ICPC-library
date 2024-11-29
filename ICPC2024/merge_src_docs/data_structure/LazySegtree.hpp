/*
基本的には acl と同じ. 二分探索だけ異なる.  

(二分探索のやり方)
```
auto check = [&](int val) -> bool { return val < v; };
int ans = seg.max_right(l, check) ;
```

*/

// template <class S, auto op, auto e, class F, auto mp, auto cmpo, auto id>
template <class S, S (*op)(S, S), S (*e)(), class F, S (*mp)(F, S), F (*cmpo)(F, F), F (*id)()>
struct lazysegtree {
  int N, sz, log;
  vector<S> d;
  vector<F> lz;

  lazysegtree() : lazysegtree(0){};                       // 必要に応じて
  lazysegtree(int n) : lazysegtree(vector<S>(n, e())){};  // 必要に応じて
  lazysegtree(vector<S> v) {
    N = v.size();
    sz = 1, log = 0;
    while (sz < N) sz *= 2, log++;
    d.assign(2 * sz, e());
    lz.assign(2 * sz, id());
    rep(i, N) d[i + sz] = v[i];
    for (int i = sz - 1; i > 0; i--) d[i] = op(d[2 * i], d[2 * i + 1]);
  }

  void update(int k) { d[k] = op(d[2 * k], d[2 * k + 1]); }
  void all_apply(int k, F f) {
    d[k] = mp(f, d[k]);
    if (k < sz) lz[k] = cmpo(f, lz[k]);
  }
  void push(int k) {
    all_apply(2 * k, lz[k]);
    all_apply(2 * k + 1, lz[k]);
    lz[k] = id();
  }
  void PUSH(int k) {
    for (int i = log; i > 0; i--) push(k >> i);
  }

  bool shift(int x, int i) { return ((x >> i) << i) != x; }

  S prod(int l, int r) {
    if (l == r) return e();
    l += sz;
    r += sz;
    for (int i = log; i > 0; i--) {
      if (shift(l, i)) push(l >> i);
      if (shift(r, i)) push((r - 1) >> i);
    }
    S sml = e(), smr = e();
    while (l < r) {
      if (l & 1) sml = op(sml, d[l++]);
      if (r & 1) smr = op(d[--r], smr);
      l >>= 1, r >>= 1;
    }
    return op(sml, smr);
  }

  void apply(int l, int r, F f) {
    if (l == r) return;
    l += sz;
    r += sz;
    for (int i = log; i > 0; i--) {
      if (shift(l, i)) push(l >> i);
      if (shift(r, i)) push((r - 1) >> i);
    }
    int ml = l, mr = r;
    while (l < r) {
      if (l & 1) all_apply(l++, f);
      if (r & 1) all_apply(--r, f);
      l >>= 1;
      r >>= 1;
    }
    l = ml, r = mr;
    rep2(i, 1, log + 1) {
      if (shift(l, i)) update(l >> i);
      if (shift(r, i)) update((r - 1) >> i);
    }
  }

  // ~~~~ 必要に応じて ~~~~~~
  void set(int p, S x) {
    p += sz;
    PUSH(p);
    d[p] = x;
    rep2(i, 1, log + 1) update(p >> i);
  }
  S get(int p) {
    p += sz;
    PUSH(p);
    return d[p];
  }
  void apply(int p, F f) {
    p += sz;
    PUSH(p);
    d[p] = mp(f, d[p]);
    rep2(i, 1, log + 1) update(p >> i);
  }
  S all_prod() { return d[1]; }
  // ~~~~~~~~~~~~~~~~~~~~~~~~

  template <typename C>
  int max_right(int l, C check) {
    assert(check(e()));
    if (l == N) return N;
    l += sz;
    PUSH(l);
    S sm = e();
    do {
      while (~l & l) l >>= 1;
      if (!check(op(sm, d[l]))) {
        while (l < sz) {
          push(l);
          l <<= 1;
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
  int min_left(int r, C check) {
    assert(check(e()));
    if (r == 0) return 0;
    r += sz;
    PUSH(r - 1);
    S sm = e();
    do {
      r--;
      while (r > 1 && r & 1) r >>= 1;
      if (!check(op(d[r], sm))) {
        while (r < sz) {
          push(r);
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