#pragma once

template<uint32_t mod> struct MontgomeryModint{
  using mint=MontgomeryModint;
  using u32=uint32_t;
  using u64=uint64_t;
  static constexpr u32 calc(){
    assert(3<=mod&&mod<1<<30);
    assert(mod&1==1);
    u32 ret=mod;
    for (int i=0;i<4;i++) ret*=2-ret*mod;
    assert(ret*mod==1);
    return ret;
  }
  static constexpr u32 reduce(const u64 v){
    u32 ret=(v+u64(u32(v)*u32(-minv))*mod)>>32;
    if (ret>=mod) ret-=mod;
    return ret;
  }
  static constexpr u32 minv=calc();
  static constexpr u32 m1=-u32(mod)%mod;
  static constexpr u32 m2=-u64(mod)%mod;

  u32 x;
  MontgomeryModint():x(0){}
  MontgomeryModint(int64_t x_){
    x_%=mod;
    if (x_<0) x_+=mod;
    x=reduce(u64(x_)*m2);
  }
  static mint raw(int x_){
    mint ret;
    ret.x=reduce(u64(x_)*m2);
    return ret;
  }
  int val()const{return reduce(x);}
  mint& operator+=(const mint &r){
    if ((x+=r.x)>=mod) x-=mod;
    return *this;
  }
  mint& operator-=(const mint &r){
    if (x<r.x) x+=mod;
    x-=r.x;
    return *this;
  }
  mint& operator*=(const mint &r){
    x=reduce(u64(x)*r.x);
    return *this;
  }
  mint& operator/=(const mint &r){return *this*=r.inv();}
  friend mint operator+(const mint &l,const mint &r){return mint(l)+=r;}
  friend mint operator-(const mint &l,const mint &r){return mint(l)-=r;}
  friend mint operator*(const mint &l,const mint &r){return mint(l)*=r;}
  friend mint operator/(const mint &l,const mint &r){return mint(l)/=r;}
  mint operator+()const{return *this;}
  mint operator-()const{return mint()-*this;}
  mint& operator++(){
    if ((x+=m1)>=mod) x-=mod;
    return *this;
  }
  mint& operator--(){
    if (x<m1) x+=mod;
    x-=m1;
    return *this;
  }
  mint operator++(int){
    mint ret=*this;
    if ((x+=m1)>=mod) x-=mod;
    return ret;
  }
  mint operator--(int){
    mint ret=*this;
    if ((x-=m1)<0) x+=mod;
    return ret;
  }
  friend bool operator==(const mint &l,const mint &r){return l.x==r.x;}
  friend bool operator!=(const mint &l,const mint &r){return l.x!=r.x;}
  mint inv()const{
    int a=mod,b=val(),u=0,v=1;
    while (b){
      int q=a/b;
      swap(a-=q*b,b);
      swap(u-=q*v,v);
    }
    assert(a==1);
    if (u<0) u+=mod;
    return mint::raw(u);
  }
  mint pow(unsigned long long k)const{
    mint ret=1,pw=*this;
    while (k){
      if (k&1) ret*=pw;
      pw*=pw;
      k>>=1;
    }
    return ret;
  }
  template<typename IO>
  friend IO &operator>>(IO &is,mint &p){
    long long x;
    is>>x;
    p=mint(x);
    return is;
  }
  template<typename IO>
  friend IO &operator<<(IO &os,const mint &p){return os<<p.x;}
};
