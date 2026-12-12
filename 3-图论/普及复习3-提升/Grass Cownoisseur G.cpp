#include<iostream>
#include<algorithm>
#include<vector>
#include<stack>
#include<queue>
using namespace std;

const int N = 1e5 + 5;
vector<int> G[N],nG[N];
int a[N],dfn[N],low[N],scc[N],siz[N];
int idx = 0,cnt = 0,in[N],topo[N],cur = 0,dp1[N],dp2[N];
stack<int> stk;
bool flag[N];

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
        } while (top != u);
    }
    return ;
}

void topo_sort() {
    queue<int> q;
    for (int i = 1;i <= cnt;i++)
        if (in[i] == 0) q.push(i);
    while (!q.empty()) {
        int u = q.front();
        q.pop(), topo[++cur] = u;
        for (int v : nG[u])
            if (--in[v] == 0) q.push(v);
    }
}

int main() {
    int n,m;
    cin >> n >> m;
    for (int i = 1;i <= m;i++) {
        int x,y;
        cin >> x >> y;
        G[x].push_back(y);
    }

    for (int i = 1;i <= n;i++)
        if (!dfn[i]) tarjan(i);
    for (int i = 1;i <= n;i++) siz[scc[i]]++;
    for (int i = 1;i <= n;i++)
        for (int v : G[i])
            if (scc[i] != scc[v]) nG[scc[i]].push_back(scc[v]);

    for (int i = 1;i <= cnt;i++) in[i] = 0;
    for (int u = 1;u <= cnt;u++)
        for (int v : nG[u]) in[v]++;
    topo_sort();

    for (int i = 1;i <= cnt;i++) dp1[i] = dp2[i] = 0;
    dp1[scc[1]] = siz[scc[1]];
    for (int i = 1;i <= cur;i++) {
        int u = topo[i];
        for (int v : nG[u])
            if (dp1[u]) dp1[v] = max(dp1[v],dp1[u] + siz[v]);
    }

    dp2[scc[1]] = siz[scc[1]];
    for (int i = cur;i >= 1;i--) {
        int u = topo[i];
        for (int v : nG[u])
            if (dp2[v]) dp2[u] = max(dp2[u],dp2[v] + siz[u]);
    }

    int ans = siz[scc[1]];
    for (int i = 1; i <= n; i++) {
        for (int v : G[i]) {
            int su = scc[i],sv = scc[v];
            if (su != sv && dp1[sv] && dp2[su])
                ans = max(ans,dp1[sv] + dp2[su] - siz[scc[1]]);
        }
    }
    cout << ans << endl;
    return 0;
}