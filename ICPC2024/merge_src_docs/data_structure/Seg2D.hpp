#define lb(v, x) (lower_bound(all(v), x) - begin(v))

template<class T, T (*op)(T, T), T (*e)()>
struct seg2d {
  int n, sz;
  vector<segtree<T, op, e>> seg;
  vector<vector<pii>> yx;
  vector<pii> sorted;
  ll inf = 1LL << 60;

  seg2d(vector<pii> &cand, vector<T> &val) : n(1), sz(cand.size()), sorted(sz) {
    // cand[i] : i 番目の座標, val[i] : i 番目の座標の初期値
    // 値が set される座標はあらかじめ cand に格納する．重複は省いておく
    while(n < sz) n *= 2;
    rep(i, sz) sorted[i] = {cand[i].first, i};
    sort(all(sorted), [&](pii &a, pii &b) {
      return (a.first == b.first)
                 ? (cand[a.second].second < cand[b.second].second)
                 : (a.first < b.first);
    });
    yx.resize(2 * n - 1), seg.resize(2 * n - 1);
    rep(i, sz) {
      yx[i + n - 1] = {{sorted[i].second, sorted[i].first}};
      vector<T> arg = {val[sorted[i].second]};
      seg[i + n - 1] = segtree<T, op, e>(arg);
      sorted[i].second = cand[sorted[i].second].second;
    }
    for(int i = n - 2; i >= 0; i--) {
      yx[i].resize((yx[2 * i + 1].size()) + (yx[2 * i + 2].size()));
      if(yx[i].empty()) continue;
      merge(all(yx[2 * i + 1]), all(yx[2 * i + 2]), yx[i].begin(),
            [&](pii &a, pii &b) {
              return (cand[a.first].second == cand[b.first].second)
                         ? (a.second < b.second)
                         : (cand[a.first].second < cand[b.first].second);
            });
      vector<T> arg((int)yx[i].size());
      rep(j, (yx[i].size())) arg[j] = val[yx[i][j].first];
      seg[i] = segtree<T, op, e>(arg);
    }
    rep(i, 2 * n - 1) {
      for(auto &[a, b] : yx[i]) a = cand[a].second;
    }
  }

  // (x, y) の値を val にする
  void update(ll x, ll y, T val) {
    int id = lb(sorted, pii(x, y));
    return update_(id, x, y, val);
  }

  // [lx, rx) * [ly, ry) を質問
  T query(ll lx, ll ly, ll rx, ll ry) {
    int lxid = lb(sorted, pii(lx, -inf));
    int rxid = lb(sorted, pii(rx, -inf));
    return (lxid >= rxid) ? e() : query_(lxid, rxid, ly, ry, 0, 0, n);
  }

  void update_(int id, ll x, ll y, T val) {
    id += n - 1;
    while(true) {
      int yid = lb(yx[id], pii(y, x));
      seg[id].set(yid, val);
      if(id == 0) break;
      id = (id - 1) / 2;
    }
  }

  T query_(int lxid, int rxid, ll ly, ll ry, int k, int l, int r) {
    if(r <= lxid || rxid <= l) return e();
    if(lxid <= l && r <= rxid) {
      int lyid = lb(yx[k], pii(ly, -inf));
      int ryid = lb(yx[k], pii(ry, -inf));
      return (lyid >= ryid) ? e() : seg[k].prod(lyid, ryid);
    }
    else {
      return op(query_(lxid, rxid, ly, ry, 2 * k + 1, l, (l + r) / 2),
                query_(lxid, rxid, ly, ry, 2 * k + 2, (l + r) / 2, r));
    }
  }
};