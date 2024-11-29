ll binary_gcd(ll x_, ll y_) {
  unsigned long long x = (x_ < 0 ? -x_ : x_), y = (y_ < 0 ? -y_ : y_);
  if (!x or !y) return x + y; // x == 0 or y == 0
  int n = countr_zero(x), m = countr_zero(y);
  x >>= n, y >>= m;
  while (x != y) {
    if (x > y) {
      x = (x - y) >> countr_zero(x - y);
    } else {
      y = (y - x) >> countr_zero(y - x);
    }
  }
  return x << (n > m ? m : n);
}