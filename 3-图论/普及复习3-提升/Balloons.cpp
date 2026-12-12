#include<cstdio>
#include<algorithm>
#include<vector>
#include<cmath>
using namespace std;

const int N = 2e5 + 5;

struct Node {
    long long x;
    double r;
} a[N];

int stk[N],top = 0;

int main() {
    int n;
    scanf("%d",&n);
    for (int i = 1;i <= n;i++)
        scanf("%lld%lf",&a[i].x,&a[i].r);
    printf("%.6lf\n",a[1].r);
    stk[++top] = 1;
    for (int i = 2;i <= n;i++) {
        double tmp = a[i].r;
        while (top > 0) {
            double lim = (double)(a[i].x - a[stk[top]].x) * (a[i].x - a[stk[top]].x) / (4.0 * a[stk[top]].r);
            if (lim < tmp) tmp = lim;
            if (tmp > a[stk[top]].r) top--;
            else break;
        }
        a[i].r = tmp, stk[++top] = i;
        printf("%.6lf\n",a[i].r);
    }
    return 0;
}