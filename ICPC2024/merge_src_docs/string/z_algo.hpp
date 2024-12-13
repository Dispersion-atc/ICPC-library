/*
- `vi z_algo(s);` : `i` 番目の要素が `LCP( s[0, n), s[i, n) )` である配列
*/

vi z_algo(string &s) {
  int n = s.size();
  vi z(n);
  z[0] = 0;
  for(int i = 1, j = 0; i < n; i++) {
    int &k = z[i];
    k = (j + z[j] <= i) ? 0 : min(j + z[j] - i, z[i - j]);
    while(i + k < n && s[k] == s[i + k]) k++;
    if(j + z[j] < i + z[i]) j = i;
  }
  z[0] = n;
  return z;
}