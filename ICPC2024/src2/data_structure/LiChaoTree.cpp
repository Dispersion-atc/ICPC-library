struct Line {
  ll a, b;
  Line(ll a, ll b) : a(a), b(b){};
  inline ll get(ll x) const { return a * x + b; }
  inline bool over(const Line &b, const ll &x) { return get(x) < b.get(x); }
};

struct LCTree {
  vll xs;
  vector<Line> seg;
  int sz;
  ll inf = 1LL << 62;

  LCTree(const vll &x) : xs(x) {
    // if (xs.size() == 0) xs = {0};
    sort(xs.begin(), xs.end());
    sz = 1;
    while (sz < xs.size()) sz <<= 1;
    while (xs.size() < sz) xs.push_back({xs.back() + 1});
    seg.assign(2 * sz, Line(0, inf));
  }

  void upd(Line L, int k, int l, int r) {
    while (true) {
      int mid = (l + r) >> 1;
      bool f = L.over(seg[k], xs[l]);
      bool g = L.over(seg[k], xs[r - 1]);
      if (f == g) {
        if (f) swap(seg[k], L);
        return;
      }
      bool mov = L.over(seg[k], xs[mid]);
      if (mov) swap(seg[k], L);
      if (f != mov) {
        k = (k << 1), r = mid;
      } else {
        k = (k << 1) + 1, l = mid;
      }
    }
  }

  void add_line(ll a, ll b) {
    Line L(a, b);
    upd(L, 1, 0, sz);
  }

  // segment 用

  void upd(Line L, int i) {
    int ub = __bit_width(i) - 1;
    int l = (sz >> ub) * (i - (1 << ub));
    int r = l + (sz >> ub);
    upd(L, i, l, r);
  }

  void add_segment(ll l, ll r, ll a, ll b) {
    l = lower_bound(xs.begin(), xs.end(), l) - xs.begin() + sz;
    r = lower_bound(xs.begin(), xs.end(), r) - xs.begin() + sz;
    Line L(a, b);
    for (; l < r; l >>= 1, r >>= 1) {
      if (l & 1) upd(L, l++);
      if (r & 1) upd(L, --r);
    }
  }

  // segment 用ここまで

  ll query(ll x) {
    int k = lower_bound(xs.begin(), xs.end(), x) - xs.begin();
    k += sz;
    ll ret = seg[k].get(x);
    while (k > 0) {
      k = k >> 1;
      ret = min(ret, seg[k].get(x));
    }
    return ret;
  }
};