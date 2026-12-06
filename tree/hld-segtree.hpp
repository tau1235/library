#pragma once

#include"tree/heavy-light-decomposition.hpp"

template<typename S,auto op,auto e>
struct HLDSegmenttree{
  int n,root;
  HeavyLightDecomposition hld;
  struct Node{
    S val,valrev;
    int sz;
    Node *l,*r;
    Node(){}
  };
  vector<Node*> seg;
  HLDSegmenttree(int n,int root=0):n(n),root(root),hld(n,root),seg(n,nullptr){}
  void add_edge(int u,int v){hld.add_edge(u,v);}
  void build(){
    hld.build();
    vector<int> w(n);
    vector<long long> sum(n+1);
    int l=0,r=0;
    while (r<n){
      while (r<n&&hld.head[hld.euler[l]]==hld.head[hld.euler[r]]) r++;
      for (int v=l;v<r;v++){
        int u=hld.g[hld.euler[v]].empty()?-1:hld.g[hld.euler[v]][0];
        w[v]=hld.sz[hld.euler[v]]-(u==hld.par[hld.euler[v]]?0:hld.sz[hld.g[hld.euler[v]][0]]);
        sum[v+1]=sum[v]+w[v];
      }
      auto dfs=[&](auto dfs,int l,int r)-> Node* {
        if (r-l==1) return newNode();
        int mid=lower_bound(sum.begin()+l,sum.begin()+r,sum[l]+(sum[r]-sum[l])/2)-sum.begin();
        if (mid==r) mid--;
        return newNode(dfs(dfs,l,mid),dfs(dfs,mid,r));
      };
      seg[l]=dfs(dfs,l,r);
      l=r;
    }
  }
  void set(int p,S x){
    Node* t=seg[hld.in[hld.head[p]]];
    set(t,hld.in[p]-hld.in[hld.head[p]],x);
  }
  S prod(int u,int v){
    int lca=hld.lca(u,v);
    S pl=e(),pr=e();
    while (hld.head[u]!=hld.head[lca]){
      int l=hld.in[hld.head[u]],r=l+seg[hld.in[hld.head[u]]]->sz;
      int ql=hld.in[hld.head[u]],qr=hld.in[u]+1;
      pl=op(pl,prod(seg[hld.in[hld.head[u]]],l,r,ql,qr).second);
      u=hld.par[hld.head[u]];
    }
    {
      int l=hld.in[hld.head[u]],r=l+seg[hld.in[hld.head[u]]]->sz;
      int ql=hld.in[lca],qr=hld.in[u]+1;
      pl=op(pl,prod(seg[hld.in[hld.head[u]]],l,r,ql,qr).second);
    }
    while (hld.head[v]!=hld.head[lca]){
      int l=hld.in[hld.head[v]],r=l+seg[hld.in[hld.head[v]]]->sz;
      int ql=hld.in[hld.head[v]],qr=hld.in[v]+1;
      pr=op(prod(seg[hld.in[hld.head[v]]],l,r,ql,qr).first,pr);
      v=hld.par[hld.head[v]];
    }
    if (v!=lca){
      int l=hld.in[hld.head[v]],r=l+seg[hld.in[hld.head[v]]]->sz;
      int ql=hld.in[lca]+1,qr=hld.in[v]+1;
      pr=op(prod(seg[hld.in[hld.head[v]]],l,r,ql,qr).first,pr);
    }
    return op(pl,pr);
  }
private:
  Node* newNode(){
    Node* t=new Node();
    t->val=t->valrev=e();
    t->l=t->r=nullptr;
    t->sz=1;
    return t;
  }
  Node* newNode(Node* l,Node* r){
    Node* ret=newNode();
    ret->val=op(l->val,r->val);
    ret->valrev=op(r->valrev,l->valrev);
    ret->l=l;ret->r=r;
    ret->sz=l->sz+r->sz;
    return ret;
  }
  Node* set(Node* t,int p,S x){
    if (t->sz==1){
      t->val=t->valrev=x;
      return t;
    }
    if (p<t->l->sz) set(t->l,p,x);
    else set(t->r,p-t->l->sz,x);
    t->val=op(t->l->val,t->r->val);
    t->valrev=op(t->r->valrev,t->l->valrev);
    return t;
  }
  pair<S,S> prod(Node* t,int l,int r,int ql,int qr){
    if (qr<=l||r<=ql) return {e(),e()};
    if (ql<=l&&r<=qr) return {t->val,t->valrev};
    pair<S,S> pl=prod(t->l,l,r-t->r->sz,ql,qr),pr=prod(t->r,l+t->l->sz,r,ql,qr);
    return {op(pl.first,pr.first),op(pr.second,pl.second)};
  }
};
