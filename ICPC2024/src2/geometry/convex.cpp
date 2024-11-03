vector<P> convex(vector<P> ps) {
  sort(ps.begin(), ps.end());
  int n = ps.size();
  vector<P> qs;
  for (auto p : ps) {
    while (true) {
      int sz = qs.size();
      if (sz > 1 && cross3(qs[sz - 1], qs[sz - 2], p) > 0)
        qs.pop_back();
      else
        break;
    }
    qs.push_back(p);
  }
  int t = qs.size();
  for (int i = n - 2; i >= 0; i--) {
    auto p = ps[i];
    while (true) {
      int sz = qs.size();
      if (sz > t && cross3(qs[sz - 1], qs[sz - 2], p) > 0)
        qs.pop_back();
      else
        break;
    }
    if (i) qs.push_back(p);
  }
  return qs;
}