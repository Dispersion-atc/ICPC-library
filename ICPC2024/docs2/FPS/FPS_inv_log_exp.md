---
title: FPS_inv_log_exp
documentation_of: //src2/FPS/FPS_inv_log_exp.cpp
---

## 使い方
- 基本的には src2/FPS/NTT.cpp をはってから使う. 
- vector<ll> に対してinv,log,fpsが出来る. 

## 注意
- inv:定数項が非零
- exp:定数項がゼロ
- log:定数項が1

## 応用
- $f^M=exp(Mlog(f))$ によって累乗がlog1つで計算可. ただし繰り返し二乗法でlog2つでNTTのみで実現できるので注意. 


### verify
- https://judge.yosupo.jp/submission/246668 (inv)
- https://judge.yosupo.jp/submission/246665 (exp)
- https://judge.yosupo.jp/submission/246664 (log)
- https://judge.yosupo.jp/submission/255470 (12/11, inv, torii)
- https://judge.yosupo.jp/submission/255471 (12/11, exp, torii)
- https://judge.yosupo.jp/submission/255472 (12/12, log, torii)