#include<bits/stdc++.h>
using namespace std;
#define int long long
const int M=3e5+5;

class{
    public:
    int cnt;
    int v[M*40],ls[M*40],rs[M*40];
    void init(){
        cnt=0;
    }
    void pushup(int p)
    {
        v[p]=v[ls[p]]+v[rs[p]];
    }
    void insert(int &p,int l,int r,int x,int val)
    {
        if(!p) p=++cnt;
        if(l==r)
        {
            v[p]+=val;
            return;
        }
        int mid=(l+r)>>1;
        if(x<=mid) insert(ls[p],l,mid,x,val);
        else insert(rs[p],mid+1,r,x,val);
        pushup(p);
    }
    int merge(int p,int q,int l,int r)
    {
        if(!p||!q) return p+q;
        if(l==r)
        {
            v[p]+=v[q];
            return p;
        }
        int mid=(l+r)>>1;
        ls[p]=merge(ls[p],ls[q],l,mid);
        rs[p]=merge(rs[p],rs[q],mid+1,r);
        pushup(p);
        return p;
    }
    int query(int p,int l,int r,int x)
    {
        if(!p) return 0;
        if(l==r) return v[p];
        int mid=(l+r)>>1;
        if(x<=mid) return query(ls[p],l,mid,x);
        else return query(rs[p],mid+1,r,x);
    }
}T;

void solve()
{
    
}

signed main(void)
{
    ios::sync_with_stdio(false);
    cin.tie(0);
    int T=1;
    while(T--) solve();
    return 0;
}