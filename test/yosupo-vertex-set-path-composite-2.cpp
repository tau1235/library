// competitive-verifier: PROBLEM https://judge.yosupo.jp/problem/vertex_set_path_composite

#include <bits/stdc++.h>
using namespace std;

#include"other/io.hpp"
#include"modint/modint.hpp"
#include"tree/hld-segtree.hpp"

using mint=modint998244353;

struct S{mint a,b;};
S op(S a,S b){return {b.a*a.a,b.a*a.b+b.b};}
S e(){return {1,0};}

int main(){
  int n,q;
  cin>>n>>q;
  vector<S> ab(n);
  for (int i=0;i<n;i++){
    int a,b;
    cin>>a>>b;
    ab[i]={a,b};
  }
  HLDSegmenttree<S,op,e> g(n);
  for (int i=0;i<n-1;i++){
    int u,v;
    cin>>u>>v;
    g.add_edge(u,v);
  }
  g.build();
  for (int i=0;i<n;i++) g.set(i,ab[i]);
  while (q--){
    int t;
    cin>>t;
    if (t==0){
      int p,c,d;
      cin>>p>>c>>d;
      g.set(p,S{c,d});
    }
    if (t==1){
      int u,v,x;
      cin>>u>>v>>x;
      S p=g.prod(u,v);
      mint ans=p.a*x+p.b;
      cout<<ans.val()<<"\n";
    }
  }
}