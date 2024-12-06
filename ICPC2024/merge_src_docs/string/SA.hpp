vi SA(vi &s) {
  int n = s.size();
  vi sa(n);
  rep(i, n) sa[i] = i;
  sort(sa.begin(), sa.end(), [&](int a, int b) {
    if(s[a] == s[b]) return a > b;
    return (s[a] < s[b]);
  });
  vi cls(n), cnt(n), c(n);
  rep(i, n) c[i] = s[i];
  for(int len = 1; len < n; len <<= 1) {
    rep(i, n) {
      if(i > 0 && c[sa[i - 1]] == c[sa[i]] && sa[i - 1] + len < n
         && c[sa[i - 1] + len / 2] == c[sa[i] + len / 2])
        cls[sa[i]] = cls[sa[i - 1]];
      else cls[sa[i]] = i;
    }
    rep(i, n) {
      cnt[i] = i;
      c[i] = sa[i];
    }
    rep(i, n) {
      int s1 = c[i] - len;
      if(s1 >= 0) sa[cnt[cls[s1]]++] = s1;
    }
    swap(cls, c);
  }
  return sa;
}

vi SA(string &s) {
  int n = s.size();
  vi a(n);
  rep(i, n) a[i] = s[i];
  return SA(a);
}

vi sa_is(vi &s, int up) {
  int n = s.size();
  if(n == 0) return {};
  vi sa(n), ls(n), sml(up + 1), sms(up + 1);
  for(int i = n - 2; i >= 0; i--) {
    ls[i] = (s[i] == s[i + 1]) ? ls[i + 1] : (s[i] < s[i + 1]);
  }
  rep(i, n) {
    if(!ls[i]) sms[s[i]]++;
    else sml[s[i] + 1]++;
  }
  rep(i, up + 1) {
    sms[i] += sml[i];
    if(i < up) sml[i + 1] += sms[i];
  }

  auto induce = [&](vi &lms) {
    rep(i, n) sa[i] = -1;
    vi buf = sms;
    for(auto d : lms) {
      if(d == n) continue;
      sa[buf[s[d]]++] = d;
    }
    // print(sa);
    buf = sml;
    sa[buf[s[n - 1]]++] = n - 1;
    rep(i, n) {
      int v = sa[i];
      if(v >= 1 && !ls[v - 1]) sa[buf[s[v - 1]]++] = v - 1;
    }
    // print(sa);

    buf = sml;
    for(int i = n - 1; i >= 0; i--) {
      int v = sa[i];
      if(v >= 1 && ls[v - 1]) sa[--buf[s[v - 1] + 1]] = v - 1;
    }
    // print(sa);
  };

  vi lms, mp(n + 1, -1); // mp : lms の inverse
  int m = 0;
  rep2(i, 1, n) {
    if(!ls[i - 1] && ls[i]) {
      mp[i] = m++;
      lms.push_back(i);
    }
  }
  // print(mp);

  induce(lms);

  if(m) {
    vi srt, rec(m); // srt = sorted_lms
    for(auto v : sa) {
      if(mp[v] != -1) srt.push_back(v);
    }
    int tmp = 0;
    rec[mp[srt[0]]] = 0;
    rep2(i, 1, m) {
      int l = srt[i - 1], r = srt[i];
      int el = (mp[l] + 1 < m) ? lms[mp[l] + 1] : n;
      int er = (mp[r] + 1 < m) ? lms[mp[r] + 1] : n;
      bool same = true;
      if(el - l != er - r) same = false;
      else {
        while(l < el) {
          if(s[l] != s[r]) break;
          l++;
          r++;
        }
        if(l == n || s[l] != s[r]) same = false;
      }
      if(!same) tmp++;
      rec[mp[srt[i]]] = tmp;
    }
    // print(rec);
    // print(srt);
    vi rec_sa = sa_is(rec, tmp);

    rep(i, m) srt[i] = lms[rec_sa[i]];
    induce(srt);
  }
  return sa;
}

/* (mississippi の例)
-1 0 -1 -1 1 -1 -1 2 -1 -1 -1 -1 
-1 1 4 7 -1 -1 -1 -1 -1 -1 -1 
10 1 4 7 0 9 8 3 6 2 5 
10 7 1 4 0 9 8 3 6 2 5 
1 1 0 
7 1 4 
-1 -1 -1 -1 
-1 -1 -1 
2 1 0 
2 1 0 
-1 7 4 1 -1 -1 -1 -1 -1 -1 -1 
10 7 4 1 0 9 8 6 3 5 2 
10 7 4 1 0 9 8 6 3 5 2 
*/

vi fast_SA(string &s) {
  int n = s.size();
  vi a(n);
  rep(i, n) a[i] = s[i];
  return sa_is(a, 255);
}