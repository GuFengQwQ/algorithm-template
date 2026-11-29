#include<bits/stdc++.h>
using namespace std;
#define int long long
const int M=1e5;

class Trie {
    public:
    int node[M][26],cnt;
    bool exist[M];
    Trie():cnt(0){
        for(int i=0;i<M;i++)
        {
            for(int j=0;i<26;j++) node[i][i]=0;
            exist[i]=0;
        }
    }
    void insert(string s){
        int p=0;
        int len=s.length();
        for(int i=0;i<len;i++)
        {
            int v=s[i]-'a';
            if(!node[p][v]) node[p][v]=++cnt;
            p=node[p][v];
        }
        exist[p]=true;
    }
    bool find(string s)
    {
        int p=0;
        int len=s.length();
        for(int i=0;i<len;i++)
        {
            int v=s[i]-'a';
            if(!node[p][v]) return false;
            p=node[p][v];
        }
        return exist[p];
    }
}T;

void solve()
{
    int n;cin >> n;
    string s;
    for(int i=1;i<=n;i++)
    {
        cin >> s;
        T.insert(s);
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