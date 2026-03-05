/* 离散化算法实现，时间复杂度：O(n log n)，主要用于排序操作*/
#include <bits/stdc++.h>
using namespace std;
const int maxn = 5e5 + 10, MAXN = maxn;

int a[maxn], b[maxn];                      // 存储原始区间端点
int dtop = 0, ctop = 0;                    // 临时数组和离散化数组的指针
int f[maxn * 2], d[maxn * 2], c[maxn * 2]; // 临时数组、离散化数组
map<int, int> Map;                         // 离散化映射表

signed main() {
    int n, k;
    cin >> n >> k;
    for (int i = 1; i <= n; i++) {
        cin >> a[i] >> b[i];
        d[++dtop] = a[i];
        d[++dtop] = b[i];
    }
    sort(d + 1, d + dtop + 1);
    for (int i = 1; i <= dtop; i++) { // 去重并建立映射关系
        if (d[i] != d[i - 1] || i == 1) {
            c[++ctop] = d[i]; // 存入离散化数组
            Map[d[i]] = ctop; // 建立原始值到离散值的映射
        }
    }
    for (int i = 1; i <= n; i++) {
        int x = Map[a[i]];
        int y = Map[b[i]];
        // 获取左右端点离散化后的值
        f[x]++; // 示例：在区间[x, y]上进行差分操作
        f[y + 1]--;
    }
    return 0;
}