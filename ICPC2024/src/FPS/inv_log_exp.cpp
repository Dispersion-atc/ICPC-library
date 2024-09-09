#include <bits/stdc++.h>
using namespace std;
using ll=long long;

const ll mod=998244353;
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
ll inv(ll n,ll mod=998244353){
    return pow(n,mod-2,mod);
}

//f*g を返す. 
#include<atcoder/convolution>
using namespace atcoder;
vector<ll> mul(vector<ll> f,vector<ll> g){
    return convolution(f,g);
}

//fの逆元を求める.
vector<ll> inv(vector<ll> f){
    int n=f.size();
    vector<ll> invf={inv(f[0])};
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
    for(int i=n-1;i>0;i--)logf[i]=(logf[i-1]*inv(i))%mod;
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

int main() {
    ll N;
    cin>>N;
    vector<ll> f(N);
    for(int i=0;i<N;i++)cin>>f[i];
    f=exp(f);
    for(int i=0;i<N;i++)cout<<f[i]<<" \n"[i==N-1];
}
