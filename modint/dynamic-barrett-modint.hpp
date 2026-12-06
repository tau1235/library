#pragma once

#include"modint/barrett.hpp"

template<int id> struct DynamicBarrettModint{
  using mint=DynamicBarrettModint;
  uint32_t x;
  static Barrett bt;
  static int mod(){return bt.m;}
  static void set_mod(int m){
    assert(1<=m&&m<uint32_t(1)<<31);
    bt=Barrett(m);
  }
  DynamicBarrettModint():x(0){}
  DynamicBarrettModint(long long x_){
    x_%=mod();
    if (x_<0) x_+=mod();
    x=(int)x_;
  }
  static mint raw(int x_){
    mint ret;
    ret.x=x_;
    return ret;
  }
  int val()const{return x;}
  mint& operator+=(const mint &r){
    if ((x+=r.x)>=mod()) x-=mod();
    return *this;
  }
  mint& operator-=(const mint &r){
    if (x<r.x) x+=mod();
    x-=r.x;
    return *this;
  }
  mint& operator*=(const mint &r){
    x=bt.mul(x,r.x);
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
    if (++x==mod()) x=0;
    return *this;
  }
  mint& operator--(){
    if (x--==0) x=mod()-1;
    return *this;
  }
  mint operator++(int){
    mint ret=*this;
    if (++x==mod()) x=0;
    return ret;
  }
  mint operator--(int){
    mint ret=*this;
    if (x--==0) x=mod()-1;
    return ret;
  }
  friend bool operator==(const mint &l,const mint &r){return l.x==r.x;}
  friend bool operator!=(const mint &l,const mint &r){return l.x!=r.x;}
  mint inv()const{
    int a=mod(),b=x,u=0,v=1;
    while (b){
      int q=a/b;
      swap(a-=q*b,b);
      swap(u-=q*v,v);
    }
    assert(a==1);
    if (u<0) u+=mod();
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
template<int id> Barrett DynamicBarrettModint<id>::bt;
using modint=DynamicBarrettModint<-1>;
