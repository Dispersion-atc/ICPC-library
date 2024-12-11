
using vvll = vector<vll>;
ll Gaussian_elimination(vvll &A, vvll &B) {
  ll det = 1;
  int r = A.size();
  assert(r == B.size());
  if(r == 0) return 0;
  int cA = A[0].size();
  int cB = B[0].size();
  int rk=0;
  rep(i, cA) {
    for(int j = rk; j < r; j++) {
      if(A[j][i] != 0) {
        swap(A[rk], A[j]);
        swap(B[rk], B[j]);
        if(rk != j) det *= -1;
        break;
      }
    }
    if(i<r)det = (det * A[i][i]) % mod;
    if(rk>=r||A[rk][i] == 0) continue;
    ll d = modpow(A[rk][i], mod - 2, mod);
    for(ll &v : A[rk]) v = (v * d) % mod;
    for(ll &v : B[rk]) v = (v * d) % mod;
    rep(j, r) {
      if(rk == j) continue;
      ll e = A[j][i];
      for(int k = rk; k < cA; k++) {
        A[j][k] = (A[j][k] - (A[rk][k] * e) % mod + mod) % mod;
      }
      rep(k, cB) { B[j][k] = (B[j][k] - (B[rk][k] * e) % mod + mod) % mod; }
    }
    rk++;
  }
//   rep(i,min(cA,r))det=(det*A[i][i])%mod;
  if(det<0)det+=mod;
  return det;
}
ll Gaussian_elimination(vvll &A) {
  vvll B(A.size(), vll(1, 0));
  return Gaussian_elimination(A, B);
}

//AX=B->(fund,basis)
pair<vll,vvll> LE(vvll &A,vll &B){
    int N=A.size();
    int M=A[0].size();
    vvll C(N,vll(1));
    rep(i,N)C[i][0]=B[i];
    Gaussian_elimination(A, C);
    vll R(M);
    vvll AN;
    vector<int> US(M,-1),Left(N,-1);
    rep(i,N){
        bool OK=(C[i][0]==0);
        for(int j=0;j<M;j++){
            if(A[i][j]!=0){
                assert(A[i][j]==1);
                US[j]=i;
                R[j]=C[i][0];
                Left[i]=j;
                OK=1;
                break;
            }
        }
        if(!OK)return {{},{}};
    }
    rep(j,M){
        if(US[j]>=0)continue;
        AN.push_back(vll(M,0));
        AN.back()[j]=1;
        rep(i,N)if(Left[i]!=-1)AN.back()[Left[i]]=(mod-A[i][j])%mod;
    }
    return {R,AN};
}

vvll inverse(vvll A) {
  int N = A.size();
  assert(N != 0 && N == A[0].size());
  vvll B(N, vll(N, 0));
  rep(i, N) B[i][i] = 1;
  ll det = Gaussian_elimination(A, B);
  return B;
}