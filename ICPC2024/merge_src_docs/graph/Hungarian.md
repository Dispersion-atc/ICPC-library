## 使い方
- $N\times N$ 行列 $A$ がある．$\sum_{i=0}^{N-1}A[i][P[i]]$ を最小化する順列 $P$ を返す
- `vector<int> P = hungarian(A);`
- 最大化したい場合は各要素を $-1$ 倍する
