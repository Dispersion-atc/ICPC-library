#include <bits/stdc++.h>
#undef UINT_MAX

using namespace std;
using namespace std::chrono;

using ll = long long;

mt19937 engine(42);
const double TIME_LIMIT = 1.0 * 1000;  // 単位 [ms]

const double UINT_MAX = 1e32;

// [from, to) の整数を返す
ll random_ll(ll from, ll to) {
  return engine() % (to - from) + from;
}

// random string 関係
const string ALPHABET_SMALL = "abcdefghijklmnopqrstuvwxyz";
const string ALPHABET_LARGE = "ABCDEFGHIJKLMNOPQRSTUVWXYZ";
const string NUMBER = "0123456789";
char random_char(string &S) {
  return S[engine() % S.size()];
}
string random_string(string &S, ll N) {
  string ans = "";
  for (int i = 0; i < N; ++i) {
    ans += random_char(S);
  }
  return ans;
}

void memo() {
  uniform_real_distribution<double> dist1(0.0, 1.0);
  normal_distribution<float> dist2(1.0f, 0.5f);

  double r1 = dist1(engine);
  double r2 = dist2(engine);

  return;
}

// 開始からの時間 [ms] を測定する構造体
// 宣言時にタイマー on になるため、最初に宣言すること
struct Timer {
  double start_time;
  double TIME_LIMIT = 2.0 * 1000;  // 時間の上限 [単位：ms]

  Timer(double TL) : TIME_LIMIT(TL) { start_time = get_time(); }

  double get_time() {
    return duration_cast<milliseconds>(system_clock::now().time_since_epoch()).count();
  }

  double get_elapsed_time() { return get_time() - start_time; }

  double get_elapsed_ratio() { return get_elapsed_time() / TIME_LIMIT; }

  // 現在の時刻が TIME_LIMIT * (num / den) 以内か。-20 ms
  // は実行時間のブレ対策
  bool is_in_time(int num = 1, int den = 1) {
    return get_elapsed_time() < TIME_LIMIT * num / den - 20;
  }
};
