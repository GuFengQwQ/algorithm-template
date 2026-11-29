#include<bits/stdc++.h>
using namespace std;
#define int long long

int Sqrt_Decomposition(int n)//对i从1-n进行[n/i]求和
{
    int l=1,r,ans=0;;
    while(l<=n)
    {
        r=n/(n/l);
        ans+=(r-l+1)*(n/l);
        l=r+1;
    }
    return ans;
}