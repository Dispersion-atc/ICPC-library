vi LCP(string &s, vi sa) {
  int n = s.size();
  vi rank(n), lcp(n - 1);
  rep(i, n) rank[sa[i]] = i;
  for (int i = 0, h = 0; i < n; i++) {
    if (rank[i] + 1 < n) {
      int j = sa[rank[i] + 1];
      while (max(i, j) + h < n && s[i + h] == s[j + h]) h++;
      lcp[rank[i]] = h;
      if (h > 0) --h;
    }
  }
  return lcp;
}