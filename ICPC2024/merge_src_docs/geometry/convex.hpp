using P = pair<ll, ll>;

ll cross3(P &a, P &b, P &c) {
  return (b.first - a.first) * (c.second - a.second)
         - (b.second - a.second) * (c.first - a.first);
}

// 凸包上の点を反時計回りに返す
vector<P> convex(vector<P> ps) {
  sort(ps.begin(), ps.end());
  // ps.erase(unique(ps.begin(), ps.end()), ps.end()); // 重複がある場合
  int n = ps.size();
  vector<P> qs;
  for(auto p : ps) {
    while(true) {
      int sz = qs.size();
      // 一直線上で高々2点にする場合は ">=" にする
      if(sz > 1 && cross3(qs[sz - 1], qs[sz - 2], p) >= 0) qs.pop_back();
      else break;
    }
    qs.push_back(p);
  }
  int t = qs.size();
  for(int i = n - 2; i >= 0; i--) {
    auto p = ps[i];
    while(true) {
      int sz = qs.size();
      // 一直線上で高々2点にする場合は ">=" にする
      if(sz > t && cross3(qs[sz - 1], qs[sz - 2], p) >= 0) qs.pop_back();
      else break;
    }
    if(i) qs.push_back(p);
  }
  return qs;
}