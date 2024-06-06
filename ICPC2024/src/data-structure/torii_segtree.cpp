#include <bits/stdc++.h>
using namespace std;

int target;

template<typename S>
struct segtree{
  S op(S a,S b){return max(a,b);}
  S e(){return -1;}

  int sz,N;
  vector<S>seg;

  segtree(int n){
    // 初期化不要のとき
    sz=1;
    N=n;
    while(sz<n)sz<<=1;
    seg.assign(2*sz,e());
  }

  segtree(int n,vector<S>init){
    // 初期化が必要なとき
    sz=1;
    N=n;
    while(sz<n)sz<<=1;
    seg.assign(2*sz,e());
    for(int i=0;i<n;i++)seg[i+sz]=init[i];
    for(int k=sz-1;k>0;k--)seg[k]=op(seg[2*k],seg[2*k+1]);
  }

  void set(int k,S x){
    k+=sz;
    seg[k]=x;
    while(k>>=1){
      seg[k]=op(seg[2*k],seg[2*k+1]);
    }
  }

  S query(int a,int b){
    S L=e(),R=e();
    for(a+=sz,b+=sz;a<b;a>>=1,b>>=1){
      if(a&1)L=op(L,seg[a++]);
      if(b&1)R=op(seg[--b],R);
    }
    return op(L,R);
  }

  S get(S k){return seg[k+sz];}

  bool check(int v){return v<target;}
  
  int find_sub(int a,S tmp,bool type){
    // max_right -> type == ture の分岐のみ必要
    // min_left -> type == false の分岐のみ必要
    while(a<sz){
      if(type){
        a=2*a;
        if(check(op(tmp,seg[a]))){
          tmp=op(tmp,seg[a]);
          a+=1;
        }
      }
      else{
        a=2*a+1;
        if(check(op(seg[a],tmp))){
          tmp=op(seg[a],tmp);
          a-=1;
        }
      }
    }
    return a+1-type-sz;
  }

  int max_right(int l){
    // f(op(a[l], a[l + 1], ..., a[r - 1])) = true となる最大の r
    // assert(0 <= l && l <= _n)
    // assert(f(e()))
    S L=e();
    l+=sz;
    while(true){
      while((l&1)==0)l>>=1;
      if(!check(op(L,seg[l])))return find_sub(l,L,true);
      L=op(L,seg[l]);
      l++;
      if((l&(-l))==l)break;
    }
    return N;
  }

  int min_left(int r){
    // f(op(a[l], a[l + 1], ..., a[r - 1])) = true となる最小の l
    // assert(0 <= r && r <= _n)
    // assert(f(e()))
    r+=sz;
    S R=e();
    while(true){
      r--;
      while((r>1)&&(r&1))r>>=1;
      if(!check(op(seg[r],R)))return find_sub(r,R,false);
      R=op(seg[r],R);
      if((r&(-r))==r)break;
    }
    return 0;
  }
};