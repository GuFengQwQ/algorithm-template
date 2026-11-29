#include<bits/stdc++.h>
using namespace std;
#define int long long
const int M=2e5+5;

int n;
int d1[M],d2[M];
string s;

void manacher()
{
    for(int i=1,l=1,r=-1;i<=n;i++)
    {
        int k=i>r?1:min(d1[r-i+l],r-i+1);
        while(i-k>=1&&i+k<=n&&s[i-k]==s[i+k]) k++;
        d1[i]=k--;
        if(i+k>r) l=i-k,r=i+k;
    }
    for(int i=1,l=1,r=-1;i<=n;i++)
    {
        int k=i>r?0:min(d2[r-i+l+1],r-i+1);
        while(i-k-1>=1&&i+k<=n&&s[i-k-1]==s[i+k]) k++;
        d2[i]=k--;
        if(i+k>r) l=i-k+1,r=i+k;
    }
}

signed main(void)
{
    cin >> n;
    cin >> s;
    s=" "+s;
    manacher();
    for(int i=1;i<=n;i++) cout << d1[i] << " \n"[i==n];
    for(int i=1;i<=n;i++) cout << d2[i] << " \n"[i==n];
    return 0;
}