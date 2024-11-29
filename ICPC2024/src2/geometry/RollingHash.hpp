// verify : https://atcoder.jp/contests/abc331/submissions/me

const ll mod = (1LL << 61) - 1;
using i128 = __int128_t;
ll add(ll a, ll b) { return (a += b) >= mod ? a - mod : a; }
ll mul(ll a, ll b) {
  i128 c = (i128)a * b;
  return add(c >> 61, c & mod);
}