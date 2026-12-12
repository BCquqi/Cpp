#include<iostream>
#include<vector>
#include<algorithm>
#include<cstring>
using namespace std;

const int N = 5005;

int del_u,del_v;
bool vis[N];
vector<int> now,best;
vector<int> G[N];

inline bool check(int x, int y)
{return (x == del_u && y == del_v) || (x == del_v && y == del_u);}

void dfs(int u) {
    vis[u] = true;
    now.push_back(u);
    for (int v : G[u])
        if (!vis[v] && !check(u,v)) dfs(v);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);
    int n,m;
    cin >> n >> m;
    vector<pair<int,int> > edge;
    for (int i = 1;i <= m;i++) {
        int u, v;
        cin >> u >> v;
        G[u].push_back(v), G[v].push_back(u);
        edge.emplace_back(u,v);
    }
    for (int i = 1;i <= n;i++)
        sort(G[i].begin(),G[i].end());
    if (m == n - 1) {
        del_u = del_v = 0;
        dfs(1);
        for (auto i : now) cout << i << ' ';
        cout << '\n';
    } else {
        best.assign(n + 1,n + 1);
        for (auto e : edge) {
            del_u = e.first, del_v = e.second;
            now.clear();
            memset(vis,false,sizeof vis);
            dfs(1);
            if (now.size() == n && now < best) best = now;
        }
        for (auto i : best) cout << i << ' ';
        cout << '\n';
    }
    return 0;
}