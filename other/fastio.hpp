#pragma once

namespace fastio{
struct Pre{
  char num[10000*4];
  constexpr Pre():num(){
    for (int i=0;i<10000;i++){
      int n=i;
      for (int j=3;j>=0;j--){
        num[i*4+j]=n%10|'0';
        n/=10;
      }
    }
  }
} constexpr pre;
struct FastIO{
  static constexpr int SZ=1<<16;
  char ibuf[SZ],obuf[SZ],out[100];
  int ipl=0,ipr=0,opr=0;
  inline void load(){
    int n=ipr-ipl;
    memmove(ibuf,ibuf+ipl,n);
    ipl=0,ipr=n;
    ipr+=fread(ibuf+ipr,1,SZ-ipr,stdin);
    if (feof(stdin)&&ipr<SZ) ibuf[ipr++]='\n';
  }
  inline void read_char(char &c){
    if (ipl==ipr) load();
    c=ibuf[ipl++];
  }
  template<typename T>
  inline void read_int(T &x){
    if (ipl+100>ipr) load();
    bool minus=false;
    char c;
    do read_char(c); while (c<'-');
    if (c=='-'){
      minus=true;
      read_char(c);
    }
    x=0;
    assert('0'<=c&&c<='9');
    while ('0'<=c&&c<='9'){
      x=x*10+(c&15);
      read_char(c);
    }
    if (minus) x=-x;
  }
  inline void write_char(char c){
    if (opr==SZ) flush();
    obuf[opr++]=c;
  }
  template<typename T>
  inline void write_int(T x){
    if(opr+100>SZ) flush();
    if (x==0){
      write_char('0');
      return;
    }
    if (x<0){
      write_char('-');
      x=-x;
    }
    int outp=100;
    for (;x>=10000;outp-=4){
      memcpy(out+outp-4,pre.num+(x%10000)*4,4);
      x/=10000;
    }
    if (x>=1000) memcpy(out+outp-4,pre.num+x*4,4),outp-=4;
    else if (x>=100) memcpy(out+outp-3,pre.num+x*4+1,3),outp-=3;
    else if (x>=10) memcpy(out+outp-2,pre.num+x*4+2,2),outp-=2;
    else memcpy(out+outp-1,pre.num+x*4+3,1),outp-=1;
    memcpy(obuf+opr,out+outp,100-outp);
    opr+=100-outp;
  }
  inline void flush(){
    fwrite(obuf,1,opr,stdout);
    opr=0;
  }
  template<typename T,enable_if_t<is_integral_v<T>,int> = 0>
  inline FastIO &operator>>(T &x){
    read_int(x);
    return *this;
  }
  template<typename T,enable_if_t<is_integral_v<T>,int> = 0>
  inline FastIO &operator<<(T x){
    write_int(x);
    return *this;
  }
  inline FastIO &operator<<(char c){
    write_char(c);
    return *this;
  }
  ~FastIO(){
    flush();
  }
} io;
}
#define cin fastio::io
#define cout fastio::io
