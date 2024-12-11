#include "../../merge_src_docs/template/24_template.hpp"

int N, Q, score;
vector<int> A, cnt;

void Add(int idx) {
  if(cnt[A[idx]] & 1) score++;
  cnt[A[idx]]++;
}

void Remove(int idx) {
  cnt[A[idx]]--;
  if(cnt[A[idx]] & 1) score--;
}

auto AddL = Add;
auto AddR = Add;
auto RemoveL = Remove;
auto RemoveR = Remove;

vi L, R, ans;
void restore(int i) {
  // i 番目のクエリの答えを保存
  ans[i] = score;
}

void run_Mo() {
  int W = max(1, int(N / sqrt(Q * 2.0 / 3.0)));
  vector<int> qi(Q);
  rep(i, Q) qi[i] = i;
  sort(qi.begin(), qi.end(), [&](int i, int j) {
    int posi = L[i] / W, posj = L[j] / W;
    if(posi != posj) return posi < posj;
    if(posi & 1) return R[i] > R[j];
    return R[i] < R[j];
  });

  int nl = 0, nr = 0;
  vector<int> ans(Q);
  for(auto i : qi) {
    while(nl > L[i]) AddL(--nl);
    while(nr < R[i]) AddR(nr++);
    while(nl < L[i]) RemoveL(nl++);
    while(nr > R[i]) RemoveR(--nr);
    restore(i);
  }
}

// https://atcoder.jp/contests/abc242/tasks/abc242_g
void solve1() {
  cin >> N;
  A.resize(N);
  cnt.resize(N);
  for(auto &a : A) cin >> a, a--;
  cin >> Q;
  
  L.resize(Q), R.resize(Q), ans.resize(Q);
  rep(i, Q) {
    ll l, r; cin >> l >> r;
    l--, r--;
    r++;
    L[i] = l, R[i] = r;
  }
  score = 0;
  run_Mo();
  
  rep(i, Q) cout << ans[i] << '\n';
  
  
  return;
}

int main() {
  solve1();
  
  return 0;
}
