
using ll=long long;

const ll mod=998244353;
const ll root=3;

ll modpow(ll a,ll n){
    a%=mod;
    if(n==0)return 1;
    if(n%2)return (a*modpow(a,n-1))%mod;
    ll t=modpow(a,n/2);
    return (t*t)%mod;
}

void FFT(vector<ll> &A,bool rev=0){
    int n=A.size();
    vector<ll> LOOP;
    for(int m=n;m>1;m>>=1)LOOP.emplace_back(m);
    if(rev)reverse(LOOP.begin(),LOOP.end());
    for(int m:LOOP){
        ll omega=modpow(root,(mod-1)/m);
        if(rev)omega=modpow(omega,mod-2);
        for(int s=0;s<n/m;++s){
            ll w=1;
            for(int i=0;i<m/2;++i){
                ll L=A[s*m+i];
                ll R=(A[s*m+i+m/2]*(rev?w:1))%mod;
                A[s*m+i]=(L+R)%mod;
                A[s*m+i+m/2]=((L-R+mod))*(rev?1:w)%mod;
                w=(w*omega)%mod;
            }
        }
    }
};

vector<ll> convolution(vector<ll> &A,vector<ll> &B){
    int siz=A.size()+B.size()-1;
    int n=1;
    while(n<siz)n<<=1;
    vector<ll> NA(A.begin(),A.end()),NB(B.begin(),B.end());
    NA.resize(n);
    NB.resize(n);
    FFT(NA);FFT(NB);
    for(int i=0;i<n;i++)NA[i]=(NA[i]*NB[i])%mod;
    FFT(NA,1);
    ll invn=modpow(n,mod-2);
    for(int i=0;i<n;i++)NA[i]=(NA[i]*invn)%mod;
    return NA;
}
