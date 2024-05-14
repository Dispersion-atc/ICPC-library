// https://judge.yosupo.jp/submission/180759
#pragma GCC optimize("O3")
#pragma GCC target("avx2")
#include <bits/stdc++.h>
using namespace std;

constexpr int mod = 998244353;
using u32 = uint32_t;
using u64 = uint64_t;
using poly = vector<u32>;

struct Montgomery {
  u32 mod;
  u32 mod2;
  u32 n_inv;
  u32 r;
  u32 r2;

  Montgomery() = default;
  Montgomery(u32 mod) : mod(mod) {
    assert(mod % 2);
    assert(mod < (1 << 30));
    n_inv = -mod & 3;
    for (int i = 0; i < 4; i++) {
      n_inv *= 2u + n_inv * mod;
    }
    assert(n_inv * mod == -1u);

    mod2 = 2 * mod;
    r = (1ULL << 32) % mod;
    r2 = r * u64(r) % mod;
  }

  u32 shrink(u32 val) const { return std::min(val, val - mod); }

  u32 shrink2(u32 val) const { return std::min(val, val - mod2); }

  u32 shrink_n(u32 val) const { return std::min(val, val + mod); }

  u32 shrink2_n(u32 val) const { return std::min(val, val + mod2); }

  /// @brief
  /// @tparam strict
  /// @param val
  /// @return
  template <bool strict = false>
  u32 reduce(u64 val) const {
    u32 res = (val + u32(val) * n_inv * u64(mod)) >> 32;
    if constexpr (strict) res = shrink(res);
    return res;
  }

  /// @brief
  /// @tparam strict
  /// @param a
  /// @param b
  /// @return
  template <bool strict = false>
  u32 mul(u32 a, u32 b) const {
    u64 val = u64(a) * b;
    u32 res = (val + u32(val) * n_inv * u64(mod)) >> 32;
    if constexpr (strict) res = shrink(res);
    return res;
  }

  /// @brief CUM
  /// @tparam in_space cum
  /// @param b cum
  /// @param e cum
  /// @return Cum
  template <bool in_space = false>
  u32 power(u32 b, u32 e) const {
    if constexpr (!in_space) b = mul(b, r2);
    u32 res = r;
    for (; e > 0; e >>= 1) {
      if (e & 1) res = mul(res, b);
      b = mul(b, b);
    }
    res = shrink(res);
    return res;
  }
};

void cum(poly &inp) {
  while (inp.size() && inp.back() == 0) {
    inp.pop_back();
  }

  if (inp.empty()) inp = {0};
}

struct NTT {
  Montgomery mt;
  int mod, g = 3;
  vector<u32> w, wr;

  /// @brief
  /// @param modd
  NTT(int modd) {
    mt = Montgomery(modd);
    mod = modd;
  }

  /// @brief
  /// @param k
  void calc(int k) {
    // k++;
    if (__lg(w.size()) == k) return;
    w = {mt.r};
    wr = {mt.r};
    w.resize(1 << k);
    wr.resize(1 << k);
    for (int i = 0; i < k; i++) {
      u32 tmp = mt.power(g, mod >> i + 2);
      u32 tmp2 = mt.power<1>(tmp, mod - 2);
      for (int j = 0; j < (1 << i); j++) {
        w[j + (1 << i)] = mt.mul(w[j], tmp);
        wr[j + (1 << i)] = mt.mul(wr[j], tmp2);
      }
    }
  }

  /// @brief
  /// @param inp
  void ntt(poly &inp) {
    int sz = __lg(inp.size());
    calc(sz);
    for (int k = 0; k < sz; k++) {
      for (int bl = 0; bl < (1 << sz); bl += (1 << (sz - k))) {
        u32 wj = w[bl >> (sz - k)];
        for (int i = 0; i < (1 << (sz - k - 1)); i++) {
          u32 a = inp[bl + i], b = mt.mul<1>(inp[bl + i + (1 << (sz - k - 1))], wj);
          inp[bl + i] = mt.shrink(a + b);
          inp[bl + i + (1 << (sz - k - 1))] = mt.shrink_n(a - b);
        }
      }
    }
  }

  /// @brief
  /// @param inp
  void intt(poly &inp) {
    int sz = __lg(inp.size());
    calc(sz);

    for (int k = sz - 1; k >= 0; k--) {
      for (int bl = 0; bl < (1 << sz); bl += (1 << (sz - k))) {
        u32 wj = wr[bl >> (sz - k)];
        for (int i = 0; i < (1 << (sz - k - 1)); i++) {
          u32 a = inp[bl + i], b = inp[bl + i + (1 << (sz - k - 1))];
          inp[bl + i] = mt.shrink(a + b);
          inp[bl + i + (1 << (sz - k - 1))] = mt.mul<1>(wj, mt.shrink_n(a - b));
        }
      }
    }
  }

  /// @brief
  /// @param a
  /// @param b
  /// @return
  poly mul(poly &a, poly &b) {
    int sz = a.size() + b.size() - 1;
    // sz = 1e6;
    int k = __lg(max(1, sz - 1)) + 1;

    a.resize(1 << k);
    b.resize(1 << k);

    ntt(a);
    ntt(b);

    for (int i = 0; i < (1 << k); i++) {
      u32 kalbomb = mt.mul(a[i], mt.r2);
      kalbomb = mt.mul(kalbomb, mt.power(mod + 1 >> 1, k));
      a[i] = mt.mul<1>(kalbomb, b[i]);
    }

    intt(a);
    // cum(a);

    return a;
  }
};

int32_t main() {
  ios::sync_with_stdio(0);
  cin.tie(0);

  NTT pizda(998'244'353);
  int n, m;
  cin >> n >> m;

  poly a(n), b(m);
  for (auto &i : a) {
    cin >> i;
  }

  for (auto &i : b) {
    cin >> i;
  }

  // for (int i = 0; i < 100; i++) {
  a = pizda.mul(a, b);
  // }

  a.resize(n + m - 1);

  for (auto i : a) {
    cout << i << ' ';
  }

  cout << '\n';
}
