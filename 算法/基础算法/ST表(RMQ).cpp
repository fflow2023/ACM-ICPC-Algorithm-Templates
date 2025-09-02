// 静态区间可重复贡献查询 预处理O(nlogn) 查询O1
#include <bits/stdc++.h>
using namespace std;
const int MAXN = 2e5+5;
int Log[MAXN]; // 预处理 Log2 值
void init_log() {
    Log[1] = 0;
    for (int i = 2; i < MAXN; i++)
        Log[i] = Log[i / 2] + 1;
}

int st_and[MAXN][20]; // 区间按位与
void init_and(int n, int a[]) {
    for (int i = 1; i <= n; i++)
        st_and[i][0] = a[i];
    for (int j = 1; j <= Log[n]; j++)
        for (int i = 1; i + (1 << j) - 1 <= n; i++)
            st_and[i][j] = st_and[i][j - 1] & st_and[i + (1 << (j - 1))][j - 1];
}
int query_and(int l, int r) {
    int k = Log[r - l + 1];
    return st_and[l][k] & st_and[r - (1 << k) + 1][k];
}

int st_gcd[MAXN][20]; // 区间gcd
void init_gcd(int n, int a[]) {
    for (int i = 1; i <= n; i++)
        st_gcd[i][0] = a[i];
    for (int j = 1; j <= Log[n]; j++)
        for (int i = 1; i + (1 << j) - 1 <= n; i++)
            st_gcd[i][j] =
                gcd(st_gcd[i][j - 1], st_gcd[i + (1 << (j - 1))][j - 1]);
}
int query_gcd(int l, int r) {
    int k = Log[r - l + 1];
    return gcd(st_gcd[l][k], st_gcd[r - (1 << k) + 1][k]);
}

int st_max[MAXN][20]; // 区间最大值
void init_max(int n, int a[]) {
    for (int i = 1; i <= n; i++)
        st_max[i][0] = a[i];
    for (int j = 1; j <= Log[n]; j++)
        for (int i = 1; i + (1 << j) - 1 <= n; i++)
            st_max[i][j] =
                max(st_max[i][j - 1], st_max[i + (1 << (j - 1))][j - 1]);
}
int query_max(int l, int r) {
    int k = Log[r - l + 1];
    return max(st_max[l][k], st_max[r - (1 << k) + 1][k]);
}
