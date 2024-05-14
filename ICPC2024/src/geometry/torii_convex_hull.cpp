using ll = long long;
using P = pair<ll, ll>;

ll cross3(P a, P b, P c) {
  return (b.first - a.first) * (c.second - a.second) - (b.second - a.second) * (c.first - a.first);
}

vector<P> convex_hull(vector<P> ps) {
  // ps はソートされた状態
  vector<P> qs;
  int n = ps.size();
  for (auto p : ps) {
    // 一直線上で高々2点にする場合は ">=" にする
    while (qs.size() > 1 && cross3(qs[qs.size() - 1], qs[qs.size() - 2], p) > 0) {
      qs.pop_back();
    }
    qs.push_back(p);
  }
  int t = qs.size();
  for (int i = n - 2; i >= 0; i--) {
    P p = ps[i];
    while (qs.size() > t && cross3(qs[qs.size() - 1], qs[qs.size() - 2], p) > 0) {
      qs.pop_back();
    }
    qs.push_back(p);
  }
  qs.pop_back();
  return qs;
}
