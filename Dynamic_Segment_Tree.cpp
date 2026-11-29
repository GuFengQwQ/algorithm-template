#include<bits/stdc++.h>
using namespace std;
#define int long long
const int MAXN=2e5+5;

int n,cnt,root;
int sum[MAXN<<1],ls[MAXN<<1],rs[MAXN<<1];

void update(int &p,int l,int r,int k,int v)
{
    if(!p) p=++cnt;
    if(l==r)
    {
        sum[p]+=v;
        return;
    }
    int mid=(l+r)/2;
    if(k<=mid)
    {
        update(ls[p],l,mid,k,v);
    }else
    {
        update(rs[p],mid+1,r,k,v);
    }
    sum[p]=sum[ls[p]]+sum[rs[p]];
}

int query(int p,int l,int r,int ql,int qr)
{
    if(!p) return 0;
    if(l>=ql&&r<=qr) return sum[p];
    int mid=(l+r)/2,ans=0;
    if(ql<=mid) ans+=query(ls[p],l,mid,ql,qr);
    if(qr>mid) ans+=query(rs[p],mid+1,r,ql,qr);
    return ans;
}

signed main(void)
{

}