#include<bits/stdc++.h>
using namespace std;
#define int long long
const int M=2e5+5;

class{
    public:
    const int inf=1e18;
    int tot,root;
    int v[M],son[M][2],fa[M],cnt[M],siz[M];
    void init(){
        tot=root=0;
        ins(inf),ins(-inf);
    }
    void pushup(int p){siz[p]=siz[son[p][0]]+siz[son[p][1]]+cnt[p];}
    int dir(int x){return son[fa[x]][1]==x;}
    int add(int val,int from){
        tot++;
        v[tot]=val,siz[tot]=cnt[tot]=1,fa[tot]=from;
        return tot;
    }
    void rotate(int x){
        int y=fa[x],z=fa[y];
        int k=dir(x);
        if(z) son[z][dir(y)]=x;
        fa[x]=z;
        if(son[x][k^1]) fa[son[x][k^1]]=y;
        son[y][k]=son[x][k^1];
        son[x][k^1]=y,fa[y]=x;
        pushup(y),pushup(x);
    }
    void splay(int x,int y){
        while(fa[x]!=y){
            if(fa[fa[x]]!=y) rotate((dir(x)^dir(fa[x]))?x:fa[x]);
            rotate(x);
        }
        if(!y) root=x;
    }
    void prepare(int val){
        int u=root;
        if(!u) return;
        while(v[u]!=val&&son[u][val>v[u]]) u=son[u][val>v[u]];
        splay(u,0);
    }
    void ins(int val){
        int u=root,from=0;
        while(v[u]!=val&&u) from=u,u=son[u][val>v[u]];
        if(u) cnt[u]++;
        else{
            u=add(val,from);
            if(from) son[from][val>v[from]]=u;
        }
        splay(u,0);
    }
    void del(int val){
        int l=get(val,0),r=get(val,1);
        splay(l,0),splay(r,l);
        if(cnt[son[r][0]]>1) cnt[son[r][0]]--,splay(son[r][0],0);
        else son[r][0]=0,pushup(r),pushup(l);
    }
    int get(int val,int type){
        prepare(val);
        int u=root;
        if(v[u]<val&&!type) return u;
        if(v[u]>val&&type) return u;
        u=son[u][type];
        while(son[u][type^1]) u=son[u][type^1];
        splay(u,0);
        return u;
    }
    int rnk(int val){
        prepare(val);
        return siz[son[root][0]];
    }
    int kth(int k){
        k++;
        int u=root;
        while(1){
            if(siz[son[u][0]]>=k){
                u=son[u][0];
            }else if(siz[son[u][0]]+cnt[u]>=k){
                splay(u,0);
                return v[u];
            }else{
                k-=siz[son[u][0]+cnt[u]];
                u=son[u][1];
            }
        }
    }
}Splay;

signed main(void){
    ios::sync_with_stdio(false);
    cin.tie(0);
    
}