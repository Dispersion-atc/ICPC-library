template <class T, T (*op)(T, T), T (*e)()>
struct SWAG {
  vector<T> a0, a1, r0, r1;
  T f0 = e(), f1 = e();

  void push_s0(const T &x) {
    a0.push_back(x);
    r0.push_back(f0 = op(x, f0));
  }
  void push_s1(const T &x) {
    a1.push_back(x);
    r1.push_back(f1 = op(f1, x));
  }
  void recalc() {
    while (!a1.empty()) {
      push_s0(a1.back());
      a1.pop_back();
    }
    r1.clear();
    f1 = e();
  }

  void push(const T &x) {
    if (a0.empty()) {
      push_s0(x);
      recalc();
    } else {
      push_s1(x);
    }
  }
  void pop() {
    if (a0.empty()) recalc();
    a0.pop_back();
    r0.pop_back();
    f0 = r0.empty() ? e() : r0.back();
  }
  T query() { return op(f0, f1); }
};