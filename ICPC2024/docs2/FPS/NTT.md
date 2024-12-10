---
title: NTT
documentation_of: //src2/FPS/NTT.cpp
---

## 使い方
- vector<ll> 同士の畳み込み積をmod998244353で計算. 

## 注意
- 計算結果は元の数列の長さの和-1を2冪に拡大しているため, for(auto )とかで出力すると非想定な0が出る恐れあり. 

### verify
- https://judge.yosupo.jp/submission/246660
- https://judge.yosupo.jp/submission/255120 (Convolution, 12/08, kari)
- https://judge.yosupo.jp/submission/255469 (Convolution, 12/11, torii)