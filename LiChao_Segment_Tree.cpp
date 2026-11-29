#include<bits/stdc++.h>
using namespace std;
#define int long long
const int M=1e5+7;
const int N=39989;
const double eps=1e-10;

int n,tot,lastans,op;

struct li{
    double k,b;
}line[M];

class {
    public:
    int v[(N<<2)+7];
    double calc(int id,int x)
    {
        return line[id].b + line[id].k * x;
    }
    int cmp(double a,double b)
    {
        if(a-b>eps) return 1;
        else if(b-a>eps) return -1;
        else return 0;
    }
    void add(int x1,int y1,int x2,int y2)
    {
        tot++;
        if(x1==x2)
        {
            line[tot].k=0,line[tot].b=max(y1,y2);
        }else
        {
            line[tot].k=1.0*(y2-y1)/(x2-x1),line[tot].b=y1-line[tot].k*x1;
        }
    }
    void update(int p,int ul,int ur,int l,int r,int id)
    {
        if(ul>=l&&ur<=r)
        {
            upd(p,ul,ur,id);
            return;
        }
        int mid=(ul+ur)>>1;
        if(mid>=l) update(p<<1,ul,mid,l,r,id);
        if(mid<r) update(p<<1|1,mid+1,ur,l,r,id);
    }
    void upd(int p,int l,int r,int id)
    {
        int &s=v[p],mid=(l+r)>>1;
        int bmid=cmp(calc(id,mid),calc(s,mid));
        if(bmid>0||(!bmid&&s>id)) swap(id,s);
        int bl=cmp(calc(id,l),calc(s,l));
        int br=cmp(calc(id,r),calc(s,r));
        if(bl>0||(!bl&&id<s)) upd(p<<1,l,mid,id);
        if(br>0||(!br&&id<s)) upd(p<<1|1,mid+1,r,id);
    }
    int chmax(int id1,int id2,int d)
    {
        int b=cmp(calc(id1,d),calc(id2,d));
        if(b>0) return id1;
        else if(b<0) return id2;
        else return id1<id2?id1:id2;
    }
    int query(int p,int l,int r,int d)
    {
        if(d>r||d<l) return 0;
        int mid=(l+r)>>1;
        if(l==r) return v[p];
        return chmax(v[p],chmax(query(p<<1,l,mid,d),query(p<<1|1,mid+1,r,d),d),d);
    }
}T;

void solve()
{
    tot=lastans=0;
    memset(T.v,0,sizeof(T.v));
    cin >> n;
    auto get=[&](int x,int mod)
    {
        return (x+lastans-1)%mod+1;
    };
    while(n--)
    {
        cin >> op;
        if(op==0)
        {
            int k;cin >> k;
            cout << (lastans=T.query(1,1,N,get(k,N))) << endl;
        }else
        {
            int x1,x2,y1,y2;
            cin >> x1 >> y1 >> x2 >> y2;
            x1=get(x1,N),x2=get(x2,N),y1=get(y1,1e9),y2=get(y2,1e9);
            if(x1>x2) swap(x1,x2),swap(y1,y2);
            T.add(x1,y1,x2,y2);
            T.update(1,1,N,x1,x2,tot);
        }
    }
}

signed main(void)
{
    ios::sync_with_stdio(false);
    cin.tie(0);
    int T=1;
    while(T--) solve();
    return 0;
}