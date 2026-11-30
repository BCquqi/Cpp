#include<iostream>
#include<cstring>
#include<algorithm>
#include<cstdlib>
#include<ctime>
#include<vector>
#include<map>
using namespace std;

const int N = 1000005;

struct Rec {
    int op,x,y;
} a[N],b[N];

int n,m;
int p[N];
int nxt[N],deg[N];
int solved[N];

struct PairK {
    int c,l;
};

struct CmpK {
    bool operator()(const PairK &u,const PairK &v) const {
        if (u.c != v.c) return u.c < v.c;
        return u.l < v.l;
    }
};

map<PairK,int,CmpK> mpk;
vector<int> plist[N];
vector<int> inl[N],inr[N];

void solve() {
    cin >> n >> m;
    for (int i = 1;i <= n;i++) {
        cin >> a[i].op >> a[i].x;
        if (a[i].op == 1 || a[i].op == 2) cin >> a[i].y;
        else a[i].y = 0;
    }
    int Ttry = 80;
    bool okans = false;
    vector<int> ansv;
    while (Ttry--) {
        for (int i = 1;i <= n;i++) p[i] = i;
        random_shuffle(p + 1,p + 1 + n);
        for (int i = 1;i <= n;i++) b[i] = a[p[i]];
        for (int i = 1;i <= m;i++) {
            inl[i].clear();
            inr[i].clear();
        }
        mpk.clear();
        for (int i = 1;i <= n;i++) {
            plist[i].clear();
            solved[i] = 0;
            nxt[i] = 0;
        }
        int cntp = 0;
        for (int i = 1;i <= n;i++) {
            if (b[i].op == 2 && b[i].y != 0) {
                PairK pk;
                pk.c = b[i].x;
                pk.l = b[i].y;
                if (mpk.find(pk) == mpk.end()) {
                    cntp++;
                    mpk[pk] = cntp;
                }
                plist[mpk[pk]].push_back(i);
            }
        }
        int flagbad = 0;
        for (int i = 1;i <= n;i++) {
            if (b[i].op == 1 && b[i].y != 0) {
                PairK pk;
                pk.c = b[i].y;
                pk.l = b[i].x;
                map<PairK,int,CmpK>::iterator it = mpk.find(pk);
                if (it != mpk.end()) {
                    int idp = it->second;
                    if (!plist[idp].empty()) {
                        int j = plist[idp].back();
                        plist[idp].pop_back();
                        nxt[j] = i;
                        solved[i] = 1;
                        solved[j] = 1;
                    }
                }
            }
        }
        for (int i = 1;i <= n;i++) {
            if (b[i].op != 2) inl[b[i].x].push_back(i);
            if (b[i].op != 1) inr[b[i].x].push_back(i);
        }
        for (int i = 1;i <= n;i++) {
            if (!solved[i]) {
                if (b[i].op == 1) {
                    int yy = b[i].y;
                    if (yy >= 1 && yy <= m) {
                        if (inr[yy].empty()) {
                            flagbad = 1;
                            break;
                        } else {
                            int u = inr[yy].back();
                            inr[yy].pop_back();
                            nxt[u] = i;
                        }
                    } else {
                        flagbad = 1;
                        break;
                    }
                }
                if (b[i].op == 2) {
                    int rr = b[i].y;
                    if (rr >= 1 && rr <= m) {
                        if (inl[rr].empty()) {
                            flagbad = 1;
                            break;
                        } else {
                            int v = inl[rr].back();
                            inl[rr].pop_back();
                            nxt[i] = v;
                        }
                    } else {
                        flagbad = 1;
                        break;
                    }
                }
            }
        }
        if (flagbad) continue;
        for (int i = 1;i <= n;i++) deg[i] = 0;
        for (int i = 1;i <= n;i++) {
            if (nxt[i] >= 1 && nxt[i] <= n) deg[nxt[i]]++;
        }
        ansv.clear();
        for (int i = 1;i <= n;i++) {
            if (deg[i] == 0) {
                int u = i;
                int steps = 0;
                while (u >= 1 && u <= n && steps <= n) {
                    ansv.push_back(p[u]);
                    steps++;
                    u = nxt[u];
                }
            }
        }
        if ((int)ansv.size() == n) {
            okans = true;
            cout << "Yes" << endl;
            for (int i = 0;i < (int)ansv.size();i++) {
                if (i) cout << ' ';
                cout << ansv[i];
            }
            cout << endl;
            break;
        }
    }
    if (!okans) cout << "No" << endl;
    return ;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);
    srand((unsigned int)time(0));
    int T;
    cin >> T;
    while (T--) solve();
    return 0;
}