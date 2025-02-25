#include <bits/stdc++.h>
using namespace std;

template<class T = int>
struct P {
  T A[2];

  P() { A[0] = A[1] = 1; }
  P(T a, T b) { A[0] = a, A[1] = b; }

  const T &operator[](size_t n) const & { return A[n]; }

  // x++, 引数は必ず int
  P operator++(int) {
    P ret = *this;
    this->A[0] += 1;
    this->A[1] += 1;
    return ret;
  }
  // ++x
  P &operator++() {
    this->A[0] += 1;
    this->A[1] += 1;
    return *this;
  }
  P operator+() const { return *this; }
  P operator-() const { return P(-A[0], -A[1]); }

  // 代入演算子, 四則演算
  P &operator=(const P &rhs) {
    this->A[0] = rhs.A[0];
    this->A[1] = rhs.A[1];
    return *this;
  }
  P &operator+=(const P &rhs) {
    this->A[0] += rhs[0];
    this->A[1] += rhs[1];
    return *this;
  }
  friend P operator+(const P &lhs, const P &rhs) { return P(lhs) += rhs; }

  // 比較関数
  friend bool operator==(const P &lhs, const P &rhs) {
    return lhs[0] == rhs[0] && lhs[1] == rhs[1];
  }
  friend bool operator<(const P &lhs, const P &rhs) {
    return lhs[0] < rhs[0] || lhs[0] == rhs[0] && lhs[1] < rhs[1];
  }
  friend bool operator>(const P &lhs, const P &rhs) { return rhs < lhs; }
  friend bool operator<=(const P &lhs, const P &rhs) { return !(lhs > rhs); }
  // C++20 以降なら宇宙船演算子が使える
  friend auto operator<=>(const P &lhs, const P &rhs) {
    if(lhs.A[0] != rhs.A[0]) return lhs.A[0] <=> rhs.A[0];
    else {
      // 以下は return lhs.A[1] <=> rhs.A[1]; と等価
      auto a = lhs.A[1], b = rhs.A[1];
      return a == b ? strong_ordering::equal
                    : (a < b ? strong_ordering::less : strong_ordering::greater);
    }
  }

  // メンバ関数
  long long norm() { return (long long)A[0] * A[0] + (long long)A[1] * A[1]; }
};

template<class T>
istream &operator>>(istream &in, P<T> &x) {
  T a, b;
  in >> a >> b;
  x[0] = a, x[1] = b;
  return in;
}
template<class T>
ostream &operator<<(ostream &out, P<T> x) {
  return out << x[0] << " " << x[1];
}

int main() {
  P<int> f(1, 0), g(2, 2);
  cout << (f + g) << endl;
  cout << (++f) << endl;

  if(f < g) f = g;
  cout << f << ", " << g << endl;

  return 0;
}
