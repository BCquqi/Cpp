#include<iostream>
#include<cstdio>
#include<unordered_map>
using namespace std;

const int N = 5005,mod = 998244353;
int n,dp[N][N];
string s;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);
    freopen("brackets.in","r",stdin);
    freopen("brackets.out","w",stdout);
    cin >> n >> s;
    dp[0][0] = 1;
    int l = 0,r = 0;
    for (int i = 0;i < n;i++) {
        for (int j = 0;j <= i;j++) {
            if (s[i] == '(') {
                if (j == 0) dp[i + 1][j] += dp[i][j], dp[i + 1][j] %= mod;
                else dp[i + 1][j - 1] += dp[i][j], dp[i + 1][j - 1] %= mod;
                dp[i + 1][j] += dp[i][j], dp[i + 1][j] %= mod;
            } else {
                int k = l - r + j;
                if (k == 0) dp[i + 1][j + 1] += dp[i][j], dp[i + 1][j + 1] %= mod;
                else dp[i + 1][j] += dp[i][j], dp[i + 1][j] %= mod;
                dp[i + 1][j + 1] += dp[i][j], dp[i + 1][j + 1] %= mod;
            }
        }
        if (s[i] == '(') l++;
        else r++;
    }
    if (l != r) cout << 0 << endl;
    else cout << dp[n][0] << endl;
    return 0;
}