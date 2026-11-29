#include<bits/stdc++.h>
using namespace std;
#define int long long

void solve()
{
    string s,t;
    cin >> s >> t;
    int n=s.length(),m=t.length();
    vector<int> nxt(m+1,0);
    nxt[0]=0;
    for(int i=1,j=0;i<m;i++)
    {
        while(j>0&&t[i]!=t[j])
        {
            j=nxt[j-1];
        }
        if(t[i]==t[j]) j++;
        nxt[i]=j;
    }
    for(int i=0,j=0;i<n;i++)
    {
        while(j>0&&s[i]!=t[j]) j=nxt[j-1];
        if(s[i]==t[j]) j++;
        if(j>=m)
        {
            cout << i-j+2 << endl;
            j=nxt[j-1];
        }
    }
    for(int i=0;i<m;i++) cout << nxt[i] << " \n"[i==m-1];
}

signed main(void)
{
    ios::sync_with_stdio(false);
    cin.tie(0);
    int T=1;cin >> T;
    while(T--) solve();
    return 0;
}