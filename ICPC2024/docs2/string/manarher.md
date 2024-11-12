---
title: manarher
documentation_of: //src/string/manarher.cpp
---

## 使い方
- `vi m = manarher(string s)` : 各文字について，その文字を中心とした最大の回文の半径を返す．`aaabaaa` -> `1 2 1 4 1 2 1`
- 偶数長の回文も取得しない場合：この場合，直径が得られる．`aaabaaa` -> `1 2 3 2 1 0 7 0 1 2 3 2 1 `
```c+++
  string t = ".";
  rep(i, s.size()) {
    t += s[i];
    t += '.';
  }
  vi res = manarher(t);
  rep2(i, 1, 2 * n) cout << (2 * ans[i] - 1) / 2 << ' ';
```

### verify
- https://judge.yosupo.jp/submission/248802 (Enumerate Palindromes)