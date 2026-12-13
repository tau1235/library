#pragma once

#include"ds/sparse-table.hpp"

template<typename S,auto cmp,auto e>
struct StaticRMQ{
  int n,sz,log;
  vector<S> a;
  static constexpr auto op=[](S a,S b)-> S {return cmp(a,b)?a:b;};
  SparseTable<S,op,e> st;
  vector<int> bit;
  StaticRMQ(){}
  StaticRMQ(const vector<S> &v):a(v){
    n=(int)v.size();
    log=0;
    while (1<<log<=n) log++;
    while ((int)a.size()%log) a.push_back(e());
    sz=(int)a.size();
    vector<S> a2(sz/log,e());
    for (int i=0;i<sz/log;i++) for (int j=0;j<log;j++) a2[i]=op(a2[i],a[i*log+j]);
    st=SparseTable<S,op,e>(a2);
    bit=vector<int>(sz);
    for (int i=sz-1,now=0;i>=0;i--){
      now=(now<<1)&((1<<log)-1);
      while (now&&cmp(a[i],a[i+msb(now&-now)])) now^=now&-now;
      bit[i]=now|=1;
    }
  }
  S prod(int l,int r){
    assert(0<=l&&l<=r&&r<=n);
    if (r-l<=log) return small(l,r);
    S ret=op(small(l,l+log),small(r-log,r));
    l=(l+log-1)/log,r=r/log;
    ret=op(ret,st.prod(l,r));
    return ret;
  }
  S small(int l,int r){
    if (r-l==0) return e();
    return a[l+msb(bit[l]&((1<<(r-l))-1))];
  }
  int msb(int x){return 31-__builtin_clz(x);}
};
