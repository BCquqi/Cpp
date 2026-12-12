#include<iostream>
#include<vector>
#include<algorithm>
using namespace std;

const int N = 1e5 + 5;
int f[N],rt[N],siz[N],fa[N],vis[N];
int tim,ans;

int find(int v) {
    if (v == -1) return -1;
    if (f[v] == v) return v;
    return f[v] = find(f[v]);
}

int findrt(int v) {
    v = find(v);
    if (rt[v] == v) return v;
    return rt[v] = findrt(rt[v]);
}

void root(int v) {
    v = find(v);
    int root = v,child = -1;
    while (v != -1) {
        int p = find(fa[v]);
        fa[v] = child, rt[v] = root, child = v, v = p;
    }
    siz[root] = siz[child];
    return ;
}

void merge(int a,int b) {
    tim++;
    vector<int> p1,p2;
    int lca = -1;
    while (lca == -1) {
        if (a != -1) {
            a = find(a), p1.push_back(a);
            if (vis[a] == tim) {
                lca = a;
                break;
            }
            vis[a] = tim, a = fa[a];
        } if (b != -1) {
            b = find(b), p2.push_back(b);
            if (vis[b] == tim) {
                lca = b;
                break;
            }
            vis[b] = tim, b = fa[b];
        }
    }
    for (auto v : p1) {
        f[v] = lca;
        if (v == lca) break;
        ans--;
    }
    for (auto v : p2) {
        f[v] = lca;
        if (v == lca) break;
        ans--;
    }
    return ;
}

void add(int a,int b) {
    a = find(a),b = find(b);
    if (a == b) return ;
    int ca = findrt(a),cb = findrt(b);
    if (ca != cb) {
        ans++;
        if (siz[ca] > siz[cb])
            swap(a,b), swap(ca,cb);
        root(a);
        fa[a] = b, rt[a] = b, siz[cb] += siz[a];
    } else merge(a,b);
    return ;
}

void init(int n) {
    tim = 0,ans = 0;
    for (int i = 1;i <= n;i++)
        f[i] = i,rt[i] = i,siz[i] = 1,fa[i] = -1,vis[i] = 0;
    return ;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);
    int n,m,cas = 1;
    while (cin >> n >> m && (n != 0 || m != 0)) {
        init(n);
        for (int i = 1;i <= m;i++) {
            int a,b;
            cin >> a >> b;
            add(a,b);
        }
        int q;
        cin >> q;
        cout << "Case " << cas++ << ":" << endl;
        while (q--) {
            int a,b;
            cin >> a >> b;
            add(a,b);
            cout << ans << endl;
        }
        cout << endl;
    }
    return 0;
}