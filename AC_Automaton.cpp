#include<bits/stdc++.h>
using namespace std;
#define int long long
const int M=2e6+7;

class ac{
    public:
    int trie[M][26]={0},fail[M]={0},cnt=0;
    int exist[M]={0};
    void insert(string s)
    {
        int p=0;
        int len=s.length();
        for(int i=0;i<len;i++)
        {
            int v=s[i]-'a';
            if(!trie[p][v]) trie[p][v]=++cnt;
            p=trie[p][v];
        }
        exist[p]++;
    }
    void build()
    {
        queue<int> q;
        for(int i=0;i<26;i++) if(trie[0][i]) q.push(trie[0][i]);
        while(q.size())
        {
            int u=q.front();
            q.pop();
            for(int i=0;i<26;i++){
                if(trie[u][i])
                {
                    fail[trie[u][i]]=trie[fail[u]][i];
                    q.push(trie[u][i]);
                }else
                {
                    trie[u][i]=trie[fail[u]][i];
                }
            }
        }
    }
    int query(string s)
    {
        int u=0,res=0,len=s.length();
        for(int i=0;i<len;i++)
        {
            int v=s[i]-'a';
            u=trie[u][v];
            for(int j=u;j&&exist[j]!=-1;j=fail[j])
            {
                res+=exist[j];
                exist[j]=-1;//如果需要重复计数同一模式串就把这行删去
            }
        }
        return res;
    }
}AC;

void solve()
{
    int n;cin >> n;
    string s;
    for(int i=1;i<=n;i++)
    {
        cin >> s;
        AC.insert(s);
    }
    AC.build();
    cin >> s;
    cout << AC.query(s) << endl;
}

signed main(void)
{
    ios::sync_with_stdio(false);
    cin.tie(0);
    int T=1;
    while(T--) solve();
    return 0;
}