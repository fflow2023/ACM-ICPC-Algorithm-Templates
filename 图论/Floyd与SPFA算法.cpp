/*
最短路径算法合集：Floyd（多源）、Bellman-Ford（单源带负权）、SPFA（单源带负权优化）
*/
#include <bits/stdc++.h>
using namespace std;
int n, m, s; // 点数、边数、起点

// Floyd算法：多源最短路径，O(n^3)
void Floyd(){
    int f[100][100]; // 距离矩阵（需初始化INF）
    for(int k = 1; k <= n; ++k) // 中间点枚举
        for(int i = 1; i <= n; ++i) // 起点枚举
            for(int j = 1; j <= n; ++j) // 终点枚举
                f[i][j] = min(f[i][j], f[i][k] + f[k][j]); // 松弛操作
}

namespace BellmanFord { // Bellman-Ford算法：单源带负权最短路，O(n*m)
    const int maxn = 1001;
    const int maxedges = 110000;
    int d[maxn], x[maxedges], y[maxedges], w[maxedges]; // 距离数组和边集
    
    void BellmanFord() {
        memset(d, 0x3f, sizeof(d)); // 初始化距离为INF
        d[s] = 0; // 起点距离为0
        for (int k = 1; k < n; ++k) // 进行n-1轮松弛
            for (int i = 1; i <= m; ++i) // 遍历所有边
                d[y[i]] = min(d[y[i]], d[x[i]] + w[i]); // 松弛操作
    }
    
    void solve() {
        scanf("%d %d %d", &n, &m, &s);
        for (int i = 1; i <= m; ++i)
            scanf("%d %d %d", &x[i], &y[i], &w[i]); // 输入边
        BellmanFord();
        for (int i = 1; i <= n; ++i)
            printf("%d ", d[i] == 0x3f3f3f3f ? INT_MAX : d[i]); // 输出结果
        printf("\n");
    }
}

namespace SPFA { // SPFA算法：Bellman-Ford的队列优化，平均O(m)最坏O(nm)
    const int maxn = 210000;
    int inq[maxn], cnt[maxn], d[maxn]; // 队列标记、入队次数、距离
    vector<pair<int, int>> G[maxn]; // 邻接表存储图
    
    bool spfa() {
        queue<int> Q;
        memset(inq, 0, sizeof(inq)); // 初始化队列标记
        memset(cnt, 0, sizeof(cnt)); // 初始化入队次数
        memset(d, 0x3f, sizeof(d)); // 初始化距离
        d[s] = 0; // 起点距离为0
        inq[s] = true; // 标记入队
        Q.push(s); // 起点入队
        while (!Q.empty()) {
            int x = Q.front(); Q.pop();
            inq[x] = false; // 标记出队
            for (auto [y, w] : G[x]) { // 遍历邻接边
                if (d[y] > d[x] + w) { // 可松弛
                    d[y] = d[x] + w; // 更新距离
                    if (!inq[y]) { // 若不在队列中
                        Q.push(y); // 入队
                        inq[y] = true; // 标记入队
                        if (++cnt[y] > n) // 检测负环
                            return false;
                    }
                }
            }
        }
        return true;
    }
    
    void solve() {
        scanf("%d %d %d", &n, &m, &s);
        for (int i = 1; i <= m; ++i) {
            int x, y, w;
            scanf("%d %d %d", &x, &y, &w);
            G[x].emplace_back(y, w); // 添加有向边
        }
        spfa(); // 执行SPFA
        for (int i = 1; i <= n; ++i)
            printf("%d ", d[i] == 0x3f3f3f3f ? INT_MAX : d[i]); // 输出结果
        printf("\n");
    }
}

int main() {
    //freopen("in.txt", "r", stdin);
    SPFA::solve(); // 执行SPFA算法
    return 0;
}