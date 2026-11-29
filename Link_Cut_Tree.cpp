#include<bits/stdc++.h>
using namespace std;
#define int long long
const int M=2e5+5;

class{
    public:
    int v[M],sum[M],lazy[M];
    int son[M][2],fa[M];
    //lazy维护区间翻转
    //这里模板是使用LCT维护路径上的异或和
    void init(int n){
        for(int i=0;i<=n;i++) v[i]=sum[i]=lazy[i]=son[i][0]=son[i][1]=fa[i]=0;
    }
    void apply(int p){
        swap(son[p][0],son[p][1]);
        lazy[p]^=1;
    }
    void pushup(int p){sum[p]=sum[son[p][0]]^sum[son[p][1]]^v[p];}
    void pushdown(int p){
        if(lazy[p]){
            apply(son[p][0]),apply(son[p][1]);
            lazy[p]=0;
        }
    }
    void update(int p){
        if(!isroot(p)) update(fa[p]);
        pushdown(p);
    }
    int dir(int p){return son[fa[p]][1]==p;}
    int isroot(int p){return son[fa[p]][0]!=p&&son[fa[p]][1]!=p;}
    void rotate(int x){
        int y=fa[x],z=fa[y],k=dir(x);
        if(!isroot(y)) son[z][dir(y)]=x;
        fa[son[x][k^1]]=y,son[y][k]=son[x][k^1],son[x][k^1]=y;
        fa[x]=z,fa[y]=x;pushup(y),pushup(x);
    }
    void splay(int p){
        update(p);
        while(!isroot(p)){
            if(!isroot(fa[p])) rotate((dir(p)^(dir(fa[p])))?p:fa[p]);
            rotate(p);
        }
    }
    void access(int p){for(int pre=0;p;pre=p,p=fa[p]) splay(p),son[p][1]=pre,pushup(p);}
    void makeroot(int p){access(p),splay(p),apply(p);}
    int find(int p){
        access(p),splay(p);
        while(son[p][0]) pushdown(p),p=son[p][0];
        splay(p);return p;
    }
    void split(int u,int v){makeroot(u),access(v),splay(v);}
    void link(int u,int v){makeroot(u);if(find(v)!=u) fa[u]=v;}
    void cut(int u,int v){
        makeroot(u);
        if(find(v)==u&&fa[v]==u&&!son[v][0]) son[u][1]=fa[v]=0,pushup(u);
    }
}LCT;

signed main(void){

}