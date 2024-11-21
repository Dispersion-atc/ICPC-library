## 使い方
- 基本的には acl と同じ. 二分探索だけ異なる.  
- 二分探索だけ違う．
```c++
auto check = [&](int val) -> bool { return val < v; };
int ans = seg.max_right(l, check) ;
```