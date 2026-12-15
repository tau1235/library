#pragma once

struct LevelAncestor{
  int n,root;
  vector<vector<int>> g;
  vector<int> par,dep,len;
  vector<int> euler,in;
  vector<int> head;
  vector<vector<int>> ladder,up;
  LevelAncestor(int n,int root=0):n(n),root(root),g(n),par(n),dep(n),len(n),euler(n*2-1),head(n),in(n),ladder(n),up(n*2-1){}
  void add_edge(int u,int v){
    g[u].push_back(v);
    g[v].push_back(u);
  }
  void build(){
    {
      auto dfs=[&](auto dfs,int v,int p)-> void {
        par[v]=p;
        dep[v]=p==-1?0:dep[p]+1;
        len[v]=1;
        if (n!=1&&g[v][0]==p&&(int)g[v].size()>=2) swap(g[v][0],g[v].back());
        for (int &u:g[v]){
          if (u==p) continue;
          dfs(dfs,u,v);
          len[v]=max(len[v],len[u]+1);
          if (len[g[v][0]]<len[u]) swap(g[v][0],u);
        }
      };
      dfs(dfs,root,-1);
    }
    {
      int now=0;
      auto dfs=[&](auto dfs,int v,int p)-> void {
        if (v==root) head[v]=v;
        euler[now]=v;
        in[v]=now++;
        for (int u:g[v]){
          if (u==p) continue;
          head[u]=u==g[v][0]?head[v]:u;
          dfs(dfs,u,v);
          euler[now++]=v;
        }
      };
      dfs(dfs,root,-1);
    }
    {
      auto dfs=[&](auto dfs,int v,int p)-> void {
        if (head[v]==v){
          for (int i=0,u=v;i<len[v];i++){
            ladder[v].push_back(par[u]);
            if (u!=root) u=par[u];
          }
          reverse(ladder[v].begin(),ladder[v].end());
        }
        ladder[head[v]].push_back(v);
        for (int u:g[v]){
          if (u==p) continue;
          dfs(dfs,u,v);
        }
      };
      dfs(dfs,root,-1);
    }
    {
      vector<int> vs;
      auto calc=[&](int i){
        int b=__builtin_ctz(i+1);
        up[i].assign(b+1,-1);
        for (int j=0;j<=b;j++) up[i][j]=(int)vs.size()>1<<j?vs.rbegin()[1<<j]:-1;
      };
      int now=0;
      auto dfs=[&](auto dfs,int v,int p)-> void {
        vs.push_back(v);
        calc(now++);
        for (int u:g[v]){
          if (u==p) continue;
          dfs(dfs,u,v);
          calc(now++);
        }
        vs.pop_back();
      };
      dfs(dfs,root,-1);
    }
  }
  int la(int v,int k){
    assert(0<=v&&v<n);
    assert(0<=k&&k<=dep[v]);
    if (k==0) return v;
    int i=in[v],d=dep[v]-k;
    int j=((i+k)&-bit_ceil((unsigned int)k))-1;
    int k2=dep[euler[j]]-d;
    int u=up[j][msb(k2)],h=head[u];
    return ladder[h][len[h]+d-dep[h]];
  }
  int msb(int x){return 31-__builtin_clz(x);}
};
