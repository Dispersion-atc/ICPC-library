/*
文字列 s の suffix array, LCP array を返す
suffix array : s[sa[i]:] < s[sa[i+1]:] を満たす配列。O(|s|
log|s|) time LCP array : s[sa[i]:] と s[sa[i+1]:] の Longest
Common Prefix の長さ。O(|s|) time
*/
// mississippi -> (10 7 4 1 0 9 8 6 3 5 2)
vector<int> Suffix_array(string s) {
  int n = s.size();
  vector<int> SA(n);
  iota(SA.begin(), SA.end(), 0);
  sort(SA.begin(), SA.end(), [&](const int& a, const int& b) {
    if (s[a] == s[b]) return (a > b);
    return (s[a] < s[b]);
  });
  vector<int> classes(n), c(n), cnt(n);
  for (int i = 0; i < n; i++) c[i] = s[i];
  for (int len = 1; len < n; len <<= 1) {
    for (int i = 0; i < n; i++) {
      if (i > 0 && c[SA[i - 1]] == c[SA[i]] && SA[i - 1] + len < n &&
          c[SA[i - 1] + len / 2] == c[SA[i] + len / 2]) {
        classes[SA[i]] = classes[SA[i - 1]];
      } else {
        classes[SA[i]] = i;
      }
    }
    iota(cnt.begin(), cnt.end(), 0);
    copy(SA.begin(), SA.end(), c.begin());
    for (int i = 0; i < n; i++) {
      int s1 = c[i] - len;
      if (s1 >= 0) SA[cnt[classes[s1]]++] = s1;
    }
    classes.swap(c);
  }
  return SA;
}

// mississippi -> (1 1 4 0 0 1 0 2 1 3)
vector<int> LCP(string& s, vector<int>& SA) {
  int n = s.size();
  vector<int> rank(n);
  for (int i = 0; i < n; i++) rank[SA[i]] = i;
  vector<int> lcp(n - 1);
  for (int i = 0, h = 0; i < n; i++) {
    if (rank[i] + 1 < n) {
      int j = SA[rank[i] + 1];
      while (max(i, j) + h < n && s[i + h] == s[j + h]) h++;
      lcp[rank[i]] = h;
      if (h > 0) --h;
    }
  }
  return lcp;
}

// https://ei1333.github.io/luzhiled/snippets/string/z-algorithm.html
/*
文字列 s に対し、s[:] と s[i:]
の最長共通接頭辞の長さを記録した配列を返す O(|S|) time
*/
vector<int> z_algorithm(const string& s) {
  vector<int> prefix(s.size());
  for (int i = 1, j = 0; i < s.size(); i++) {
    if (i + prefix[i - j] < j + prefix[j]) {
      prefix[i] = prefix[i - j];
    } else {
      int k = max(0, j + prefix[j] - i);
      while (i + k < s.size() && s[k] == s[i + k]) ++k;
      prefix[i] = k;
      j = i;
    }
  }
  prefix[0] = (int)s.size();
  return prefix;
}
