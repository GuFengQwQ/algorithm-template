#include<bits/stdc++.h>
using namespace std;
#define int long long
const int M=2e5+5;

mt19937_64 rng(chrono::steady_clock::now().time_since_epoch().count());

class{
    public:
    int root,tot,val[M],siz[M],pri[M],cnt[M],son[M][2];
    void init(){tot=root=0;}
    void pushup(int p){siz[p]=siz[son[p][0]]+siz[son[p][1]]+cnt[p];}
    int newnode(int x){
        tot++;
        siz[tot]=cnt[tot]=1,val[tot]=x,pri[tot]=rng();
        return tot;
    }
    void rotate(int &rt,int type){
        int lrson=son[rt][type^1];
        son[rt][type^1]=son[lrson][type];
        son[lrson][type]=rt;
        pushup(rt),pushup(lrson);
        rt=lrson;
    }
    void insert(int &p,int x){
        if(!p){
            p=newnode(x);
            return;
        }
        siz[p]++;
        if(val[p]==x) cnt[p]++;
        else if(x<val[p]){
            insert(son[p][0],x);
            if(pri[son[p][0]]<pri[p]) rotate(p,1);//左儿右旋
        }else{
            insert(son[p][1],x);
            if(pri[son[p][1]]<pri[p]) rotate(p,0);//右儿左旋
        }
    }
    int getrnk(int p,int x){
        if(!p) return 1;
        if(val[p]==x) return siz[son[p][0]]+1;
        else if(x<val[p]) return getrnk(son[p][0],x);
        else return getrnk(son[p][1],x)+siz[son[p][0]]+cnt[p];
    }
    int getk(int p,int x){
        if(!p) return 0;
        if(x<=siz[son[p][0]]) return getk(son[p][0],x);
        else if(x<=siz[son[p][0]]+cnt[p]) return val[p];
        else return getk(son[p][1],x-cnt[p]-siz[son[p][0]]);
    }
}T;

signed main(void)
{
    ios::sync_with_stdio(false);
    cin.tie(0);
    int n;cin >> n;
    vector<int> a(n+1);for(int i=1;i<=n;i++) cin >> a[i];
    T.init();
    for(int i=1;i<=n;i++) T.insert(T.root,a[i]);
    
}