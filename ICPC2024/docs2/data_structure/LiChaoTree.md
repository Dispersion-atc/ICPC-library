---
title: LiChaoTree
documentation_of: //src/data-structure/LiChaoTree.cpp
---

## 使い方
- `LCTree LCT(X)`: 初期化. `X` は質問する $x$ 座標を列挙したもの．空だと `RE` になるかも． $N=|X|$ として計算量 $O(N\log N)$
- `LCT.add_line(a, b)` : 直線 $ax+b$ を追加．計算量 $O(\log N)$
- `LCT.add_segment(l, r, a, b)` : 線分 $ax+b\ (l \leq x \lt r)$ を追加．計算量 $O(\log^2 N)$
- `LCT.query(x)`: 最小値を取得．計算量 $O(\log N)$

### verify
- 直線：https://judge.yosupo.jp/submission/244117
- 線分：https://judge.yosupo.jp/submission/244118
- https://atcoder.jp/contests/jag2015summer-day4/submissions/60636431 (2024-12-10 disp, JAG2015 Day4-I)
