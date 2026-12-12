#include<iostream>
#include<vector>
#include<stack>
#include<queue>
#include<algorithm>
using namespace std;

const int N = 1e5 + 5;
vector<int> G[N],nG[N];
int dfn[N],low[N],scc[N],val[N],in[N],dp[N],path[N];
bool flag[N];
stack<int> stk;
int idx = 0,cnt = 0;

void tarjan(int u) {
    dfn[u] = low[u] = ++idx;
    stk.push(u), flag[u] = true;
    for (auto v : G[u]) {
        if (!dfn[v]) {
            tarjan(v);
            low[u] = min(low[u],low[v]);
        }
        else if (flag[v]) low[u] = min(low[u],dfn[v]);
    }
    if (low[u] == dfn[u]) {
        cnt++;
        int top = 0;
        do {
            top = stk.top(), stk.pop();
            scc[top] = cnt, flag[top] = false;
            val[cnt]++;
        } while (top != u);
    }
    return ;
}

void topo_sort(int x) {
    queue<int> q;
    for (int i = 1;i <= cnt;i++)
        if (in[i] == 0) q.push(i);
    while (!q.empty()) {
        int u = q.front(); q.pop();
        for (auto v : nG[u]) {
            if (dp[v] < dp[u] + val[v]) {
                dp[v] = dp[u] + val[v];
                path[v] = path[u];
            }
            else if (dp[v] == dp[u] + val[v])
                path[v] = (path[v] + path[u]) % x;
            if (--in[v] == 0) q.push(v);
        }
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);
    int n,m,x;
    cin >> n >> m >> x;
    vector<pair<int,int> > edge;
    for (int i = 1;i <= m;i++) {
        int a,b;
        cin >> a >> b;
        G[a].push_back(b);
        edge.push_back({a,b});
    }
    for (int i = 1;i <= n;i++)
        if (!dfn[i]) tarjan(i);
    for (auto &e : edge) {
        if (scc[e.first] != scc[e.second])
            e = {scc[e.first],scc[e.second]};
        else e = {0,0};
    }
    sort(edge.begin(),edge.end());
    edge.erase(remove(edge.begin(),edge.end(),make_pair(0,0)),edge.end());
    edge.erase(unique(edge.begin(),edge.end()),edge.end());
    for (auto e : edge)
        nG[e.first].push_back(e.second), in[e.second]++;
    for (int i = 1;i <= cnt;i++)
        dp[i] = val[i], path[i] = 1;
    topo_sort(x);
    int ans = 0,num = 0;
    for (int i = 1;i <= cnt;i++) ans = max(ans,dp[i]);
    for (int i = 1;i <= cnt;i++)
        if (dp[i] == ans) num = (num + path[i]) % x;
    cout << ans << endl << num << endl;
    return 0;
}