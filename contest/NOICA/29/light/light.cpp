#include<iostream>
#include<algorithm>
using namespace std;

const int N = 2e5 + 5;
int a[N],diff[N];

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);
    freopen("light.in","r",stdin);
    freopen("light.out","w",stdout);
    int n,p;
    cin >> n >> p;
    long long ori = 0; // original sum
    for (int i = 1;i <= n;i++) {
        cin >> a[i];
        ori += a[i], diff[i] = p - a[i];
    }
    sort(diff + 1,diff + n + 1);
    long long ans = ori;
    for (int i = 1;i <= n;i++) {
        long long now = ori + 1ll * diff[i] * n - 1ll * i * p;
        ans = min(ans,now);
    }
    cout << ans << endl;
    return 0;
}