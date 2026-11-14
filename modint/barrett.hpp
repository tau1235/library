#pragma once

struct Barrett{
  using u32=uint32_t;
  using u64=uint64_t;
  using u128=__uint128_t;
  u32 m;
  u64 im;
  explicit Barrett(uint32_t n=1):m(n),im(u64(-1)/n+1){assert(0<n&&n<u32(1)<<31);};
  uint64_t quo(uint64_t x)const{
    u64 q=u64((u128(x)*im)>>64);
    u32 r=x-q*m;
    return r<m?q:q-1;
  }
  uint32_t rem(uint64_t x)const{
    u64 q=u64((u128(x)*im)>>64);
    u32 r=x-q*m;
    return r<m?r:r+m;
  }
  uint32_t mul(uint32_t a,uint32_t b){return rem(u64(a)*b);}
};
