#include<iostream>
#include<algorithm>
#include<vector>
#include<queue>
#define int long long
using namespace std;

const int N = 1e5 + 5;
int in[N],f[N],cnt = 0,ans = 0;
vector<int> G[N];
queue<int> q;

signed main() {
    ios::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);
    int n,m;
    cin >> n >> m;
    for (int i = 1;i <= m;i++) {
        int a, b;
        cin >> a >> b;
        G[b].push_back(a);
        in[a]++;
    }
    for (int i = 1;i <= n;i++) f[i] = 100;
    for (int i = 1;i <= n;i++)
        if (!in[i]) q.push(i);
    while (!q.empty()) {
        int u = q.front();
        q.pop();
        cnt++, ans += f[u];
        for (auto v : G[u]) {
            f[v] = max(f[v],f[u] + 1), in[v]--;
            if (!in[v]) q.push(v);
        }
    }
    if (cnt != n) cout << "impossible" << endl;
    else cout << ans << endl;
    return 0;
}