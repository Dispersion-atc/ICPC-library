vi manarher(string &s) {
  int n = s.size(), i = 0, j = 0;
  vi res(n);
  while (i < n) {
    while (i >= j && i + j < n && s[i - j] == s[i + j]) j++;
    res[i] = j;
    int k = 1;
    while (i >= k && i + k < n && k + res[i - k] < j) {
      res[i + k] = res[i - k];
      k++;
    }
    i += k, j -= k;
  }
  return res;
}