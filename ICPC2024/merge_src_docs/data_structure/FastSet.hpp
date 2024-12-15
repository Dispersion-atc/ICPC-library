/*
64 分木． $0$ 以上 $n$ 未満の整数からなる集合を扱うことができる．
空間が $N/64$ 個の符号なし 64bit になるので，$n=1e9$ とかでもぎりぎり耐える. 
各操作が $\log N$ （ただし底は $64$）と高速である. 
- 宣言： `FS fs(n);`
- `fs.set(k)` : $k$ を追加．既に追加されていたら何もしない
- `fs.erase(k)` : $k$ を削除．既に無かったら何もしない
- `fs[k]` : $k$ が存在するかを bool 値で返す
- `fs.next(k)` : $k$ より大きい最小の要素を返す．存在しなかったら $n$ を返す
- `fs.prev(k)` : $k$ より小さい最大の要素を返す．存在しなかったら $-1$ を返す
*/
using ull = uint64_t;
const ull B = 64;
struct FS {
   ull n;
   vector<vector<ull>> a;
   FS(ull n) : n(n) {
      do a.emplace_back(n = (n + B - 1) / B);
      while(n > 1);
   }
   bool operator[](ll i) const { return a[0][i / B] >> (i % B) & 1; }
   void set(ll i) {
      for(auto& v : a) {
         v[i / B] |= 1ULL << (i % B);
         i /= B;
      }
   }
   void erase(ll i) {
      for(auto& v : a) {
         v[i / B] &= ~(1ULL << (i % B));
         if(v[i / B]) break;
         i /= B;
      }
   }
   ll next(ll i) {
      rep(h, a.size()) {
         i++;
         if(i / B >= a[h].size()) break;
         ull d = a[h][i / B] >> (i % B);
         if(d) {
            i += countr_zero(d);
            while(h--) i = i * B + countr_zero(a[h][i]);
            return i;
         }
         i /= B;
      }
      return n;
   }
   ll prev(ll i) {
      rep(h, a.size()) {
         i--;
         if(i < 0) break;
         ull d = a[h][i / B] << (~i % B);
         if(d) {
            i -= countl_zero(d);
            while(h--) i = i * B + __lg(a[h][i]);
            return i;
         }
         i /= B;
      }
      return -1;
   }
};