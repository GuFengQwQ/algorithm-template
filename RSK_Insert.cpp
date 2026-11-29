#include<bits/stdc++.h>
using namespace std;
#define int long long

vector<vector<int>> P,Q;

void RSK_insert(int x,int id)
{
    for(int i=0;i<P.size();i++)
    {
        auto it=upper_bound(P[i].begin(),P[i].end(),x);
        if(it==P[i].end())
        {
            P[i].push_back(x);
            Q[i].push_back(id);
            return;
        }
        int ind=it-P[i].begin();
        swap(P[i][ind],x);//不能swapQ表
    }
    P.push_back({x}),Q.push_back({id});
}

signed main(void)
{
    int n;vector<int> a(n);
    for(int i=0;i<n;i++) cin >> a[i];
    for(int i=0;i<n;i++) RSK_insert(a[i],i);
}