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
    NA.resize(n),NB.resize(n);

    FFT(NA);FFT(NB);
    for(int i=0;i<n;i++)NA[i]=(NA[i]*NB[i])%mod;
    FFT(NA,1);
    
    ll invn=modpow(n,mod-2);
    for(int i=0;i<n;i++)NA[i]=(NA[i]*invn)%mod;
    return NA;
}

//switch src2/FPS/NTT.cpp or naive multiple
vector<ll> mul(vector<ll> f,vector<ll> g){
    return convolution(f,g);
}

//fの逆元を求める.
vector<ll> inv(vector<ll> f){
    int n=f.size();
    vector<ll> invf={modpow(f[0],mod-2)};
    for(int k=1;k<n;k<<=1){
        vector<ll> p(k*2,0),q(k*2,0);
        for(int i=0;i<min(n,k*2);i++)p[i]=f[i];
        for(int i=0;i<k;i++)q[i]=invf[i];
        p=mul(p,q);
        p.resize(2*k);
        for(int i=0;i<k;i++){p[i]=0;p[i+k]*=-1;}
        p=mul(p,q);
        p.resize(2*k);
        for(int i=0;i<k;i++)p[i]=invf[i];
        swap(invf,p);
    }
    invf.resize(n);
    for(auto &a:invf)if(a<0)a+=mod;
    return invf;
}

//fのlogを求める.
//定数項が1でない場合はずらしておく
vector<ll> log(vector<ll> f){
    int n=f.size();
    vector<ll> invf=inv(f);
    for(int i=0;i<n-1;i++)f[i]=((i+1)*f[i+1])%mod;
    f[n-1]=0;
    vector<ll> logf=mul(f,invf);
    for(int i=n-1;i>0;i--)logf[i]=(logf[i-1]*modpow(i,mod-2))%mod;
    logf[0]=0;
    return logf;
}

vector<ll> exp(vector<ll> f){
    int n=f.size();
    vector<ll> expf={1};
    for(int i=1;i<n;i<<=1){
        expf.resize(i<<1);
        vector<ll> lg=log(expf);
        vector<ll> p=f;
        p.resize(i<<1);
        for(int j=0;j<(i<<1);j++){
            p[j]-=lg[j];
        }
        p[0]+=1;
        expf=mul(expf,p);
    }
    expf.resize(n);
    return expf;
}

