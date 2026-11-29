#include<bits/stdc++.h>
using namespace std;
#define int long long
const int N=205,M=5005;

int n,m,s,t,tot;
int head[N],to[M<<1],nxt[M<<1],limit[M<<1];//残余容量和链式前向星部分
int cur[N],dis[N];//当前弧优化

void init()
{
    tot=1;
    for(int i=0;i<=n;i++) head[i]=0;
}

void add(int u,int v,int w){
    nxt[++tot]=head[u],head[u]=tot,to[tot]=v,limit[tot]=w;
    nxt[++tot]=head[v],head[v]=tot,to[tot]=u,limit[tot]=0;
}

int maxflow(int s,int t){
    function<int(int,int)> dfs=[&](int u,int res){
        if(u==t) return res;
        int flow=0;
        for(int e=cur[u];e&&res;e=nxt[e])
        {
            cur[u]=e;
            int c=min(res,limit[e]),v=to[e];
            if(dis[v]==dis[u]+1&&c)
            {
                int k=dfs(v,c);
                flow+=k,res-=k;
                limit[e]-=k,limit[e^1]+=k;
            }
        }
        if(!flow) dis[u]=-1;
        return flow;
    };
    int flow=0;
    while(1)
    {
        queue<int> q;
        memcpy(cur,head,sizeof(cur));
        memset(dis,-1,sizeof(dis));
        q.push(s),dis[s]=0;
        while(q.size())
        {
            int u=q.front();q.pop();
            for(int e=head[u];e;e=nxt[e])
            {
                if(dis[to[e]]==-1&&limit[e]) q.push(to[e]),dis[to[e]]=dis[u]+1;
            }
        }
        if(dis[t]==-1) return flow;
        flow+=dfs(s,1e18);
    }
}

void solve()
{
    cin >> n >> m >> s >> t;
    init();
    for(int i=1,u,v,w;i<=m;i++)
    {
        cin >> u >> v >> w;
        add(u,v,w);
    }
    cout << maxflow(s,t) << endl;
}

signed main(void)
{
    ios::sync_with_stdio(false);
    cin.tie(0);
    int T=1;
    while(T--) solve();
    return 0;
}