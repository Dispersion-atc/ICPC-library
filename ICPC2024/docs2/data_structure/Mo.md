---
title: Segtree
documentation_of: //src/data-structure/Mo.cpp
---

## 使い方
- `N`, `Q`, `L`, `R`, `ans`, その他走査中に必要な情報はグローバルに持つ
- `AddL`, `AddR`, `RemoveL`, `RemoveR`, `restore` をそれぞれ定義
- `run_Mo` で実行
- ライブラリの実装例は `Range Set Query`
- ブロック幅 $W$ について
  - 左端： 一回あたり区間 $[0,W]$ 上のランダムな $2$ 点の距離と等しいので $\frac{W}{3}\times Q$
  - 右端： $i$ 番目の区間を移動するとき $N-Wi$ 個動くので $\sum_{i\leq \frac{N}{W}}N-Wi=\frac{N^2}{2W}+O(\frac{N}{W})$
  - $\frac{QW}{3}+\frac{N^2}{2W}$ を最小にする $W=\frac{\sqrt{3}N}{\sqrt{2Q}}$

### verify
- https://atcoder.jp/contests/abc174/submissions/59044700 (Range Set Query)
- https://judge.yosupo.jp/submission/244085 (Static Range Inversions Query)
- https://judge.yosupo.jp/submission/244079 (Static Range Frequency)
- https://atcoder.jp/contests/abc242/submissions/60644972 (2024-12-11 disp, ABC242-G)
