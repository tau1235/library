#pragma once

template<typename S,auto op,auto e>
struct SparseTable{
  int n;
  vector<vector<S>> table;
  SparseTable(){}
  SparseTable(const vector<S> &v){
    n=(int)v.size();
    table.push_back(v);
    for (int i=1;1<<i<=n;i++){
      table.push_back(vector<S>(n,e()));
      for (int j=0;j+(1<<i)<=n;j++){
        table[i][j]=op(table[i-1][j],table[i-1][j+(1<<(i-1))]);
      }
    }
  }
  S prod(int l,int r){
    assert(0<=l&&l<=r&&r<=n);
    if (l==r) return e();
    int k=msb(r-l);
    return op(table[k][l],table[k][r-(1<<k)]);
  }
  int msb(int x){return 31-__builtin_clz(x);}
};
