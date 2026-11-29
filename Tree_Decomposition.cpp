#include<bits/stdc++.h>
using namespace std;
#define int long long
const int M=2e5+5;

int dfn[M],top[M],son[M],rnk[M],dep[M],fa[M],siz[M];
int dfstime;
vector<vector<int>> mp(M);

void init(int n)
{
    for(int i=0;i<=n;i++)
    {
        dfn[i]=top[i]=son[i]=rnk[i]=dep[i]=fa[i]=siz[i]=0;
        mp[i].clear();
    }
    dfstime=0;
}

void dfs1(int x)
{
    siz[x]=1,dep[x]=dep[fa[x]]+1;
    for(auto y:mp[x])
    {
        if(y==fa[x]) continue;
        fa[y]=x;
        dfs1(y);
        siz[x]+=siz[y];
        son[x]=siz[y]>siz[son[x]]?y:son[x];
    }
}

void dfs2(int x)
{
    rnk[dfn[x]=++dfstime]=x;
    if(!top[x]) top[x]=x;
    if(son[x]) top[son[x]]=top[x],dfs2(son[x]);
    for(auto y:mp[x])
    {
        if(!top[y])
        {
            dfs2(y);
        }
    }
}
