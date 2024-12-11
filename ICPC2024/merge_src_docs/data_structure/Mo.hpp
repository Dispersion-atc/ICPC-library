/*
- `N`, `Q`, `L`, `R`, `ans`, その他走査中に必要な情報はグローバルに持つ
- `AddL`, `AddR`, `RemoveL`, `RemoveR`, `restore` をそれぞれ定義
- `run_Mo` で実行
- ライブラリの実装例は `Range Set Query`
*/

int N, Q, score;
vector<int> A, cnt;

void Add(int idx) {
  if(cnt[A[idx]] == 0) score++;
  cnt[A[idx]]++;
}

void Remove(int idx) {
  cnt[A[idx]]--;
  if(cnt[A[idx]] == 0) score--;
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

int main() {
  cin >> N >> Q;
  int idx = 0;

  A.resize(N);
  cnt.resize(N);

  for(int i = 0; i < N; i++) {
    cin >> A[i];
    A[i]--;
  }

  L.resize(Q);
  R.resize(Q);
  ans.resize(Q);
  rep(i, Q) {
    cin >> L[i] >> R[i];
    L[i]--;
  }
  run_Mo();
  for(auto i : ans) cout << i << '\n';
}