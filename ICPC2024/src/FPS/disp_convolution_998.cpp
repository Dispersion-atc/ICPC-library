#include <bits/stdc++.h>
using namespace std;

long long pow(long long a, long long n, long long mod) {
  long long ret(1);

  while (n > 0) {
    if (n & 1) {
      ret *= a;
      ret %= mod;
    }
    a = a * a % mod;
    n >>= 1;
  }
  return ret;
}

const long long MOD = 998244353;

// 配列 A の離散フーリエ変換を返す。引数の r は原始根にあたるもの。
template <class T = long long>
vector<T> ntt_998(vector<T> &A, T r) {
  int a = A.size();

  if (a == 1) {
    return A;
  }

  vector<T> A_even(a / 2), A_odd(a / 2);
  for (int i = 0; i < a; ++i) {
    if (i & 1) {
      A_odd[i / 2] = A[i];
    } else {
      A_even[i / 2] = A[i];
    }
  }

  T r2 = r * r % MOD;
  vector<T> F_even = ntt_998(A_even, r2);
  vector<T> F_odd = ntt_998(A_odd, r2);

  vector<T> F(a);
  T mult = 1;
  for (int i = 0; i < a / 2; ++i) {
    F_odd[i] *= mult;
    F_odd[i] %= MOD;

    F[i] = (F_even[i] + F_odd[i]) % MOD;
    F[a / 2 + i] = (F_even[i] - F_odd[i] + MOD) % MOD;
    mult *= r;
    mult %= MOD;
  }

  return F;
}

template <class T = long long>
vector<T> convolution_998(vector<T> &A, vector<T> &B) {
  const T PRIME_ROOT = 3;
  const T PRIME_ORDER = MOD - 1;  // 998244352 = 7 * 17 * 2^23. 2^23 = 8388608.

  int a = A.size(), b = B.size();
  int n = 1;
  while (n < a + b - 1) {
    n <<= 1;
  }
  assert(n <= (1 << 23));

  // ここは T の中身に応じて適切に変更すること
  T zero = 0;  // 0 に対応する元 (和の単位元)
  T one = 1;   // 1 に対応する元 (積の単位元)
  T r = pow(PRIME_ROOT, PRIME_ORDER / n,
    MOD);                         // 原始根にあたる元 (n 乗して初めて 1 になる元)
  T invr = pow(r, MOD - 2, MOD);  // r の逆元 (1 / r に対応するもの)

  vector<T> A_long(n, zero), B_long(n, zero);
  for (int i = 0; i < a; ++i) {
    A_long[i] = A[i];
  }
  for (int i = 0; i < b; ++i) {
    B_long[i] = B[i];
  }

  // dft
  vector<T> FA = ntt_998(A_long, r);
  vector<T> FB = ntt_998(B_long, r);

  vector<T> FC(n);
  for (int i = 0; i < n; ++i) {
    FC[i] = FA[i] * FB[i] % MOD;
  }

  // idft
  T invn = pow(n, MOD - 2, MOD);
  vector<T> C = ntt_998(FC, invr);
  for (int i = 0; i < n; ++i) {
    C[i] = C[i] * invn % MOD;
  }
  C.resize(a + b - 1);

  return C;
}

/*-- main --*/

// verified HERE : https://judge.yosupo.jp/submission/146727

using ll = long long;

int main() {
  // vector<long long> A{1, 2, 3, 4};
  // vector<long long> B{5, 6, 7};
  // vector<long long> C = convolution_998(A, B);
  // C = [5, 16, 34, 52, 45, 28] なら OK

  cin.tie(0);
  ios::sync_with_stdio(0);
  ll N, M;
  cin >> N >> M;
  vector<ll> A(N), B(M);
  for (auto &a : A) cin >> a;
  for (auto &b : B) cin >> b;

  vector<ll> C = convolution_998(A, B);
  for (auto &c : C) cout << c << " ";
  cout << endl;

  return 0;
}
