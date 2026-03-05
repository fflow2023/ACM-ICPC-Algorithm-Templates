// phi(n) 表示小于n且与n互素的整数个数
/*\forall k > \varphi(m)，有 A^k \equiv A^{k \mod \varphi(m) + \varphi(m)}
 * \pmod{m} 成立。*/
#include <bits/stdc++.h>
using namespace std;
const int maxn = 1000000;
int vis[maxn], prime[maxn], phi[maxn], cnt;
void init() {
    memset(vis, 0, sizeof(vis));
    phi[1] = 1;
    cnt = 0;
    for (int i = 2; i < maxn; i++) {
        if (!vis[i]) {
            prime[cnt++] = i;
            phi[i] = i - 1;
        }
        for (int j = 0; j < cnt && i * prime[j] < maxn; j++) {
            int t = i * prime[j];
            vis[t] = 1;
            if (i % prime[j] == 0) {
                phi[t] = phi[i] * prime[j];
                break;
            } else {
                phi[t] = phi[i] * phi[prime[j]];
            }
        }
    }
}
int euler(int n) { // 时间复杂度O(sqrt(n))
    int ans = n;  // 初始化结果为n
    for (int i = 2; i * i <= n; ++i)  // 遍历2到√n
        if (n % i == 0) {  // 如果i是n的质因数
            ans = ans / i * (i - 1);  // 应用公式：ans *= (1 - 1/i)
            while (n % i == 0)  // 除去所有i因子
                n /= i;
        }
    if (n > 1)  // 处理剩余的大于√n的质因数
        ans = ans / n * (n - 1);
    return ans;
}


int main() {
    init();
    for (int i = 0; i <= 10000; ++i)
        if (phi[i] != euler(i))
            printf("%d\n", i);
    return 0;
}