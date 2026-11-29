#include<bits/stdc++.h>
using namespace std;
#define int long long
const int maxn=2e5+5;

vector<vector<int>> mp(maxn);
vector<int> siz(maxn),col(maxn),big(maxn),cnt(maxn);

void dfs1(int u,int from)
{
    siz[u]=1;
    for(auto p:mp[u])
    {
        if(p!=from) dfs1(p,u),siz[u]+=siz[p];
    }
}

void add(int u,int from,int x)//清理轻儿子子树中的所有节点
{
    cnt[col[u]]+=x;;
    for(auto p:mp[u])
    {
        if(p!=from&&!big[p])
        {
            add(p,u,x);
        }
    }
}

void dfs2(int u,int from,int keep)
{
    int mx=-1,mxchild=-1;
    for(auto p:mp[u])
    {
        if(p==from) continue;
        if(siz[p]>mx)
        {
            mx=siz[p];
            mxchild=p;
        }
    }
    for(auto p:mp[u])
    {
        if(p==from||p==mxchild) continue;
        dfs2(p,u,0);
    }
    if(mxchild!=-1) dfs2(mxchild,u,1),big[mxchild]=1;
    add(u,from,1);
    if(mxchild!=-1) big[mxchild]=0;
    if(!keep) add(u,from,-1);
}