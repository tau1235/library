#pragma once

template<typename S,S (*op)(S,S),S (*e)(),typename F,S (*mapping)(F,S),F (*composition)(F,F),F (*id)()>
struct XorLazySegmentTreeNonCommutative{
  int n,log;
  int m;
  int xorval;
  vector<vector<S>> table;
  vector<vector<F>> lazy;
  XorLazySegmentTreeNonCommutative(int n){
    *this=XorLazySegmentTreeNonCommutative(vector<S>(n,e()));
  }
  XorLazySegmentTreeNonCommutative(vector<S> v){
    n=v.size();
    log=0;
    while (1<<log<n) log++;
    assert(n==1<<log);
    m=log/2;
    xorval=0;
    table=vector(m+1,vector<S>(n));
    table[0]=v;
    lazy=vector<vector<F>>(m+1);
    for (int h=0;h<=m;h++) lazy[h]=vector<F>(n>>h,id());
    for (int h=1;h<=m;h++) for (int i=0;i<n>>h;i++) update(h,i);
  }
  void set(int p,S x){
    assert(0<=p&&p<n);
    p^=xorval;
    for (int h=m;h>=0;h--) push(h,p>>h);
    table[0][p]=x;
    for (int h=1;h<=m;h++) update(h,p/=2);
  }
  S get(int p){
    assert(0<=p&&p<n);
    p^=xorval;
    for (int h=m;h>=0;h--) push(h,p>>h);
    return table[0][p];
  }
  S prod(int l,int r){
    assert(0<=l&&l<=r&&r<=n);
    return prod(0,n,l,r,log);
  }
  void apply(int l,int r,F f){
    assert(0<=l&&l<=r&&r<=n);
    apply(0,n,l,r,log,f);
  }
  void operate_xor(int x){
    assert(0<=x&&x<n);
    xorval^=x;
  }
private:
  void update(int h,int p){
    assert(1<=h&&h<=m);
    assert(0<=p&&p<n);
    int l=p<<h;
    int hl=1<<(h-1);
    for (int i=0;i<1<<(h-1);i++){
      S vl=mapping(lazy[h-1][p*2],table[h-1][l+i]),vr=mapping(lazy[h-1][p*2+1],table[h-1][l+(hl+i)]);
      table[h][l+i]=op(vl,vr);
      table[h][l+(hl+i)]=op(vr,vl);
    }
  }
  void push(int h,int p){
    assert(0<=h&&h<=m);
    assert(0<=p&&p<n);
    int l=p<<h;
    for (int i=0;i<1<<h;i++) table[h][l+i]=mapping(lazy[h][p],table[h][l+i]);
    if (h){
      lazy[h-1][p*2]=composition(lazy[h][p],lazy[h-1][p*2]);
      lazy[h-1][p*2+1]=composition(lazy[h][p],lazy[h-1][p*2+1]);
    }
    lazy[h][p]=id();
  }
  S prod(int l,int r,int ql,int qr,int h){
    if (qr<=l||r<=ql) return e();
    if (ql<=l&&r<=qr&&h<=m) return mapping(lazy[h][(l^xorval)>>h],table[h][l^xorval]);
    int mid=(l+r)/2;
    if (h<=m) push(h,(l^xorval)>>h);
    return op(prod(l,mid,ql,qr,h-1),prod(mid,r,ql,qr,h-1));
  }
  void apply(int l,int r,int ql,int qr,int h,F f){
    if (qr<=l||r<=ql) return;
    if (ql<=l&&r<=qr&&h<=m){
      lazy[h][(l^xorval)>>h]=composition(f,lazy[h][(l^xorval)>>h]);
      return;
    }
    int mid=(l+r)/2;
    if (h<=m) push(h,(l^xorval)>>h);
    apply(l,mid,ql,qr,h-1,f);apply(mid,r,ql,qr,h-1,f);
    if (1<=h&&h<=m) update(h,(l^xorval)>>h);
  }
};
