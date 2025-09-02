/*基于DFS序和RMQ的LCA算法，预处理O(n log n)，查询O(1)*/
#include <bits/stdc++.h>
using namespace std;
const int maxn = 1110000; // 至少为最大节点数的两倍

vector<int> G[maxn]; // 邻接表存储树结构
vector<int> seq;     // DFS遍历序列
int pos[maxn];       // 节点在序列中首次出现的位置
int dep[maxn];       // 节点深度
int lg[maxn];        // 预处理log2值
int a[maxn][20];     // ST表

// DFS遍历生成欧拉序和深度信息
void dfs(int x, int fa, int d) {
    dep[x] = d;                  // 记录当前节点深度
    pos[x] = seq.size();         // 记录节点首次出现位置
    seq.push_back(x);            // 加入遍历序列
    
    for (auto y : G[x]) {
        if (y != fa) {           // 避免回溯到父节点
            dfs(y, x, d + 1);    // 递归遍历子树
            seq.push_back(x);    // 回溯时再次记录当前节点
        }
    }
}

// 初始化预处理
void init(int s) {
    seq.resize(1); // 预留0号位置
    dfs(s, -1, 1); // 从根节点开始DFS
    
    const int n = seq.size() - 1; // 实际序列长度
    
    // 预处理log2值
    lg[1] = 0;
    for (int i = 2; i <= n; ++i)
        lg[i] = lg[i >> 1] + 1;
    
    // 初始化ST表
    for (int i = 1; i <= n; ++i)
        a[i][0] = seq[i]; // 基础区间为单个元素
    
    // 构建ST表
    for (int j = 1; j <= lg[n]; ++j) {
        for (int i = 1; i + (1 << j) - 1 <= n; ++i) {
            int x = a[i][j - 1], y = a[i + (1 << (j - 1))][j - 1];
            a[i][j] = (dep[x] < dep[y] ? x : y); // 取深度较小的节点
        }
    }
}

// LCA查询（O(1)时间复杂度）
inline int lca(int x, int y) {
    int L = pos[x], R = pos[y];
    if (L > R) swap(L, R); // 确保L <= R
    
    int k = lg[R - L + 1]; // 计算区间长度对应的log值
    
    // 查询区间最小值
    int l_min = a[L][k];
    int r_min = a[R - (1 << k) + 1][k];
    
    return dep[l_min] < dep[r_min] ? l_min : r_min;
}

// 计算两点间距离
inline int dist(int x, int y) {
    return dep[x] + dep[y] - 2 * dep[lca(x, y)];
}

int main() {
    // freopen("in.txt", "r", stdin);
    int n, m, s;
    scanf("%d %d %d", &n, &m, &s);
    
    // 构建树结构
    for (int i = 1; i < n; ++i) {
        int x, y;
        scanf("%d %d", &x, &y);
        G[x].push_back(y);
        G[y].push_back(x);
    }
    
    init(s); // 预处理
    
    // 处理查询
    for (int i = 0; i < m; ++i) {
        int x, y;
        scanf("%d %d", &x, &y);
        printf("%d\n", lca(x, y));
    }
    
    return 0;
}