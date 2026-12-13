#pragma once

#include"ds/static-rmq.hpp"

struct LCA{
  int n,root;
  vector<vector<int>> g;
  vector<int> euler,in;
  vector<pair<int,int>> vp;
  static constexpr auto cmp=[](pair<int,int> a,pair<int,int> b){return a<b;};
  static constexpr auto e=[](){return pair{2e9,2e9};};
  StaticRMQ<pair<int,int>,cmp,e> rmq;
  LCA(int n,int root=0):n(n),root(root),g(n),in(n),vp(n*2-1){}
  void add_edge(int u,int v){
    g[u].push_back(v);
    g[v].push_back(u);
  }
  void build(){
    int now=0;
    auto dfs=[&](auto dfs,int v,int p,int d)-> void {
      vp[now]={d,v};
      in[v]=now++;
      for (int u:g[v]){
        if (u==p) continue;
        dfs(dfs,u,v,d+1);
        vp[now++]={d,v};
      }
    };
    dfs(dfs,root,-1,0);
    rmq=StaticRMQ<pair<int,int>,cmp,e>(vp);
  }
  int lca(int u,int v){
    assert(0<=u&&u<n&&0<=v&&v<n);
    if (in[u]>in[v]) swap(u,v);
    return rmq.prod(in[u],in[v]+1).second;
  }
};
