
using vvll=vector<vll>;
ll Gaussian_elimination(vvll &A,vvll &B){
    ll det=1;
    int r=A.size();
    assert(r==B.size());
    if(r==0)return 0;
    int cA=A[0].size();
    int cB=B[0].size();
    rep(i,r){
        for(int j=i;j<r;j++){
            if(A[j][i]!=0){
                swap(A[i],A[j]);
                swap(B[i],B[j]);
                if(i!=j)det*=-1;
                break;
            }
        }
        det=(det*A[i][i])%mod;
        if(A[i][i]==0)continue;
        ll d=modpow(A[i][i],mod-2,mod);
        for(ll &v:A[i])v=(v*d)%mod;
        for(ll &v:B[i])v=(v*d)%mod;
        rep(j,r){
            if(i==j)continue;
            ll e=A[j][i];
            for(int k=i;k<cA;k++){
                A[j][k]=(A[j][k]-(A[i][k]*e)%mod+mod)%mod;
            }
            rep(k,cB){
                B[j][k]=(B[j][k]-(B[i][k]*e)%mod+mod)%mod;
            }
        }
    }
    if(det<0)det+=mod;
    return det;
}
ll Gaussian_elimination(vvll &A){
    vvll B(A.size(),vll(1,0));
    return Gaussian_elimination(A,B); 
}

vvll inverse(vvll A){
    int N=A.size();
    assert(N!=0&&N==A[0].size());
    vvll B(N,vll(N,0));
    rep(i,N)B[i][i]=1;
    ll det=Gaussian_elimination(A,B);
    return B;
}