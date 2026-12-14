#include<iostream>
#include<vector>
#include<queue>
#include<algorithm>
using namespace std;

const int N = 5e5 + 5;
int n,k,idx,top,cnt,ans;
int a[N],b[N],c[N + 2];
int to[N],deg[N],dfn[N],low[N],stk[N],vis[N],f[N];
vector<int> G[N];

void tarjan(int u) {
    dfn[u] = low[u] = ++idx, stk[++top] = u, vis[u] = 1;
    int v = to[u];
    if (!dfn[v]) {
        tarjan(v);
        low[u] = min(low[u],low[v]);
    } else if (vis[v]) low[u] = min(low[u],dfn[v]);
    if (low[u] == dfn[u]) {
        if (stk[top] == u) {
            vis[stk[top]] = 0, top--;
            return ;
        }
        ++cnt;
        while (stk[top] != u)
            G[cnt].push_back(stk[top]), vis[stk[top]] = 0, --top;
        G[cnt].push_back(stk[top]), vis[stk[top]] = 0, top--;
    }
}

void solve(int x) {
    int m = (int)G[x].size();
    for (int i = 1;i <= m;i++) c[i] = 0;
    c[m + 1] = 0;
    for (int i = 1;i <= m;i++) a[i] = G[x][m - i];
    for (int i = 1;i <= m;i++) {
        int range = i + k - f[a[i]];
        if (range <= m) c[i]++, c[range + 1]--;
        else c[i]++, c[1]++, c[range - m + 1]--;
    }
    for (int i = 1;i <= m;i++) c[i] += c[i - 1];
    int num = 0;
    for (int i = 1;i <= m;i++) {
        int y = i;
        if (y > m) y -= m;
        if (c[y] == 0) b[++num] = i;
    }
    int minn = num;
    for (int i = 1;i <= min(k,num);i++) {
        int p = 0;
        for (int j = b[i];j < b[i] + m;j++) {
            int y = j;
            while (y > m) y -= m;
            if (c[y] == 0) p++, j += k - 1;
        }
        minn = min(minn,p);
    }
    ans += minn;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);
    if (!(cin >> n >> k)) return 0;
    for (int i = 1;i <= n;i++) to[i] = deg[i] = 0;
    for (int i = 1;i <= n;i++) {
        int u,v;
        cin >> u >> v;
        if (u == v) {
            to[u] = u;
            continue;
        }
        to[u] = v, deg[v]++;
    }
    for (int i = 1;i <= n;i++)
        dfn[i] = low[i] = 0, stk[i] = vis[i] = 0;
    for (int i = 1;i <= n;i++)
        if (!dfn[i]) tarjan(i);
    for (int i = 1;i <= n;i++) f[i] = k + 1;
    queue<int> q;
    for (int i = 1;i <= n;i++)
        if (deg[i] == 0 || i == 1) {
            if (i > 1)
                f[i] = 1, ans++;
            else f[i] = 0;
            q.push(i);
        }
    while (!q.empty()) {
        int u = q.front();
        q.pop();
        if (f[u] > k)
            f[u] = 1, ans++;
        int v = to[u];
        if (v == 1) continue;
        f[v] = min(f[v],f[u] + 1);
        if (--deg[v] == 0) q.push(v);
    }
    for (int x = 1;x <= cnt;x++) solve(x);
    cout << ans << endl;
    return 0;
}