## 使い方
- 基本的には src2/FPS/NTT.cpp をはってから使う. 
- vector<ll> に対してinv,log,fpsが出来る. 

## 注意
- inv:定数項が非零
- exp:定数項がゼロ
- log:定数項が1

## 応用
- $f^M=exp(Mlog(f))$ によって累乗がlog1つで計算可. ただし繰り返し二乗法でlog2つでNTTのみで実現できるので注意. 
