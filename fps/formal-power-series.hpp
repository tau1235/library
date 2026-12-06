#pragma once

template<typename mint>
struct FormalPowerSeries:vector<mint>{
  using FPS=FormalPowerSeries;
  using ll=long long;
  using vector<mint>::vector;
  static constexpr ll mod=998244353;
  static const int max_log=23;
  inline static array<mint,30> prt,iprt,prod,iprod;
  inline static bool precalced=false;
  static void precalc(){
    if (precalced) return;
    const mint pr=3;
    prt[max_log]=pr.pow((mod-1)>>max_log);
    iprt[max_log]=pr.pow((mod-1)>>max_log).inv();
    for (int i=max_log-1;i>=0;i--){
      prt[i]=prt[i+1]*prt[i+1];
      iprt[i]=iprt[i+1]*iprt[i+1];
    }
    prod[1]=prt[2];prod[2]=prt[3];
    iprod[1]=iprt[2];iprod[2]=iprt[3];
    for (int i=3;i<max_log;i++){
      prod[i]=prod[i-1]*prt[i+1]*iprt[i-1];
      iprod[i]=iprod[i-1]*iprt[i+1]*prt[i-1];
    }
    precalced=true;
    return;
  }
  void ntt(FPS &a,bool inverse){
    precalc();
    int n=a.size();
    int log=0;
    while (n>1<<log) log++;
    assert(n==1<<log);
    if (!inverse){
      if (log&1){
        int k=log,m=1<<(k-1);
        for (int j=0;j<m;j++){
          mint r1=a[j],r2=a[j+m];
          a[j]=r1+r2,a[j+m]=r1-r2;
        }
      }
      mint z4=prt[2];
      for (int k=log-(log&1);k>=2;k-=2){
        int m=1<<(k-2);
        mint x1=1;
        for (int i=0,gi=0;i<n;i+=4*m){
          mint x2=x1*x1,x3=x2*x1;
          int j=0,j1=i,j2=i+m,j3=i+2*m,j4=i+3*m;
          for (;j<m;j++,j1++,j2++,j3++,j4++){
            mint r1=a[j1],r2=x1*a[j2],r3=x2*a[j3],r4=x3*a[j4];
            mint s1=r1+r3,s2=r2+r4,s3=r1-r3,s4=z4*(r2-r4);
            a[j1]=s1+s2,a[j2]=s1-s2,a[j3]=s3+s4,a[j4]=s3-s4;
          }
          x1*=prod[__builtin_ctz(++gi)+2];
        }
      }
    }
    else{
      mint z4=iprt[2];
      for (int k=1;k<log;k+=2){
        int m=1<<(k-1);
        mint x1=1;
        for (int i=0,gi=0;i<n;i+=4*m){
          mint x2=x1*x1,x1z4=x1*z4;
          int j=0,j1=i,j2=i+m,j3=i+2*m,j4=i+3*m;
          for (;j<m;j++,j1++,j2++,j3++,j4++){
            mint r1=a[j1],r2=a[j2],r3=a[j3],r4=a[j4];
            mint s1=r1+r2,s2=x1*(r1-r2),s3=r3+r4,s4=x1z4*(r3-r4);
            a[j1]=s1+s3,a[j2]=s2+s4,a[j3]=x2*(s1-s3),a[j4]=x2*(s2-s4);
          }
          x1*=iprod[__builtin_ctz(++gi)+2];
        }
      }
      if (log&1){
        int k=log,m=1<<(k-1);
        for (int j=0;j<m;j++){
          mint r1=a[j],r2=a[j+m];
          a[j]=r1+r2,a[j+m]=r1-r2;
        }
      }
      mint ninv=mint(n).inv();
      for (int i=0;i<n;i++) a[i]*=ninv;
    }
    return;
  }
  void ntt(){ntt(*this,false);}
  void intt(){ntt(*this,true);}
  static FPS convolution(const FPS &a,const FPS &b){
    int na=a.size(),nb=b.size();
    int nc=na+nb-1;
    int n=1;
    while (n<nc) n<<=1;
    FPS a2(n),b2(n);
    for (int i=0;i<na;i++) a2[i]=a[i];
    for (int i=0;i<nb;i++) b2[i]=b[i];
    a2.ntt();b2.ntt();
    for (int i=0;i<n;i++) a2[i]*=b2[i];
    a2.intt();
    a2.resize(nc);
    return a2;
  }
  void bitreverse(){
    int n=(int)(*this).size();
    int log=0;
    while (n>1<<log) log++;
    assert(n==1<<log);
    vector<int> btr(n,0);
    for (int i=1;i<1<<log;i++) btr[i]=(btr[i>>1]>>1)|((i&1)<<(log-1));
    for (int i=0;i<n;i++){
      int rev=btr[i];
      if (i<rev) swap((*this)[i],(*this)[rev]);
    }
  }
  void shrink(){while((*this).size()&&(*this).back()==0)(*this).pop_back();}
  FPS rev()const{
    FPS ret(*this);
    reverse(ret.begin(),ret.end());
    return ret;
  }
  FPS pre(int sz)const{
    FPS ret(min((int)(*this).size(),sz));
    for (int i=0;i<min((int)(*this).size(),sz);i++) ret[i]=(*this)[i];
    if ((int)ret.size()<sz) ret.resize(sz);
    return ret;
  }

  FPS operator+=(const FPS &r){
    if ((*this).empty()) (*this).resize(1);
    for (int i=0;i<(int)r.size();i++) (*this)[i]+=r[i];
    return *this;
  }
  FPS operator+=(const mint &r){
    if ((*this).empty()) (*this).resize(1);
    (*this)[0]+=r;
    return *this;
  }
  FPS operator-=(const FPS &r){
    if ((*this).empty()) (*this).resize(1);
    for (int i=0;i<(int)r.size();i++) (*this)[i]-=r[i];
    return *this;
  }
  FPS operator-=(const mint &r){
    if ((*this).empty()) (*this).resize(1);
    (*this)[0]-=r;
    return *this;
  }
  FPS operator*=(const FPS &r){
    if ((*this).empty()||r.empty()){
      (*this).clear();
      return *this;
    }
    return *this=convolution(*this,r);
  }
  FPS operator*=(const mint &r){
    for (int i=0;i<(int)(*this).size();i++) (*this)[i]*=r;
    return *this;
  }
  FPS operator/=(const FPS &r){
    if ((*this).size()<r.size()){
      (*this).clear();
      return *this;
    }
    int n=(*this).size()-r.size()+1;
    return *this=((*this).rev().pre(n)*r.rev().inv(n)).pre(n).rev();
  }
  FPS operator%=(const FPS &r){
    *this-=*this/r*r;
    shrink();
    return *this;
  }

  FPS operator+(const FPS &r)const{return FPS(*this)+=r;}
  FPS operator+(const mint &r)const{return FPS(*this)+=r;}
  FPS operator-(const FPS &r)const{return FPS(*this)-=r;}
  FPS operator-(const mint &r)const{return FPS(*this)-=r;}
  FPS operator*(const FPS &r)const{return FPS(*this)*=r;}
  FPS operator*(const mint &r)const{return FPS(*this)*=r;}
  FPS operator/(const FPS &r)const{return FPS(*this)/=r;}
  FPS operator%(const FPS &r)const{return FPS(*this)%=r;}

  FPS inv(int deg=-1)const{
    assert((*this)[0]!=mint(0));
    if (deg==-1) deg=(*this).size();
    FPS ret(deg);
    ret[0]=(*this)[0].inv();
    for (int d=1;d<deg;d<<=1){
      FPS f(2*d),g(2*d);
      for (int i=0;i<min((int)(*this).size(),2*d);i++) f[i]=(*this)[i];
      for (int i=0;i<d;i++) g[i]=ret[i];
      f.ntt();g.ntt();
      for (int i=0;i<2*d;i++) f[i]*=g[i];
      f.intt();
      for (int i=0;i<d;i++) f[i]=0;
      f.ntt();
      for (int i=0;i<2*d;i++) f[i]*=g[i];
      f.intt();
      for (int i=d;i<min(2*d,deg);i++) ret[i]=-f[i];
    }
    return ret.pre(deg);
  }
  FPS diff()const{
    int n=(*this).size();
    FPS ret(max(0,n-1));
    for (int i=1;i<n;i++) ret[i-1]=(*this)[i]*i;
    return ret;
  }
  FPS integral()const{
    int n=(*this).size();
    FPS ret(n+1);
    ret[0]=0;
    for (int i=1;i<=n;i++) ret[i]=(*this)[i-1]/i;
    return ret;
  }
  FPS log(int deg=-1)const{
    assert((*this)[0]==1);
    if (deg==-1) deg=(*this).size();
    return ((*this).diff()*(*this).inv(deg)).pre(deg-1).integral();
  }
  FPS exp(int deg=-1)const{
    assert((*this)[0]==0);
    int n=(*this).size();
    if (deg==-1) deg=n;
    FPS ret(1);
    ret[0]=1;
    for (int d=1;d<deg;d<<=1) ret=(ret*(pre(d*2)-ret.log(d*2)+1)).pre(d*2);
    return ret.pre(deg);
  }
  FPS pow(ll k,int deg=-1)const{
    int n=(*this).size();
    if (deg==-1) deg=n;
    FPS ret(n);
    ll shift=-1;
    mint a=1,ainv=1;
    for (int i=0;i<n;i++){
      if ((*this)[i].val()){
        shift=i;
        a=(*this)[i];
        ainv=a.inv();
        break;
      }
    }
    if (shift==-1){
      if (k==0) ret[0]=1;
      return ret.pre(deg);
    }
    if (__int128_t(shift)*k>=deg) return FPS(deg);
    for (int i=shift;i<n;i++) ret[i-shift]=(*this)[i]*ainv;
    ret=(ret.log()*k).exp();
    a=a.pow(k);
    shift*=k;
    for (int i=n-1;i>=shift;i--) ret[i]=ret[i-shift]*a;
    for (int i=0;i<shift;i++) ret[i]=0;
    return ret.pre(deg);
  }
};
