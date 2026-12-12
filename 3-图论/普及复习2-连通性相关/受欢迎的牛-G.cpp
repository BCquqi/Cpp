#include<iostream>
#include<algorithm>
#include<vector>
#include<stack>
using namespace std;

const int N = 1e4 + 5;
vector<int> G[N];
int dfn[N],low[N],scc[N],siz[N],out[N];
int idx = 0,cnt = 0;
stack<int> stk;
bool flag[N];

void tarjan(int u) {
    dfn[u] = low[u] = ++idx;
    stk.push(u),flag[u] = true;
    for (auto v : G[u]) {
        if (!dfn[v]) {
            tarjan(v);
            low[u] = min(low[u],low[v]);
        } else if (flag[v]) low[u] = min(low[u],dfn[v]);
    }
    if (low[u] == dfn[u]) {
        cnt++;
        int top = 0;
        do {
            top = stk.top(),stk.pop();
            scc[top] = cnt,flag[top] = false, siz[cnt]++;
        } while (top != u);
    }
    return ;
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
    for (int i = 1;i <= n;i++)
        for (auto v : G[i])
            if (scc[i] != scc[v]) out[scc[i]]++;
    int ans = 0,num = 0;
    for (int i = 1;i <= cnt;i++) {
        if (out[i]) continue;
        ans = siz[i], num++;
    }
    cout << (num == 1 ? ans : 0) << endl;
    return 0;
}