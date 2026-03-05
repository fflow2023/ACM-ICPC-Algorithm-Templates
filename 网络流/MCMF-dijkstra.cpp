// 最小费用最大流问题可通过势函数消除负权 O(fmlog⁡n) f为最大流量
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
#define endl '\n'
#define int long long
#define pb push_back
#define pii pair<int, int>
#define FU(i, a, b) for (int i = (a); i <= (b); ++i)
#define FD(i, a, b) for (int i = (a); i >= (b); --i)
const int MOD = 1e9 + 7;
const int inf = 1 << 30; // 表示无穷大

const int maxn = 21000; // 最大节点数

// 边结构体：记录终点、容量、费用、反向边索引
struct edge {
    int to, cap, cost, rev;
    edge() {}
    edge(int to, int cap, int cost, int rev)
        : to(to), cap(cap), cost(cost), rev(rev) {}
};

// 最小费用最大流算法实现类
struct MCMF {
    int n;                // 节点数
    int h[maxn];          // 势能数组（用于处理负权边）
    int d[maxn];          // 最短路径距离数组
    int pre[maxn];        // 前驱节点数组（记录增广路径）
    int num[maxn];        // 前驱边在邻接表中的索引
    vector<edge> G[maxn]; // 邻接表存储图结构

    // 初始化函数：清空邻接表
    void init(int n) {
        this->n = n;
        for (int i = 0; i <= n; ++i)
            G[i].clear();
    }

    // 添加边函数：同时添加正向边和反向边
    void add_edge(int from, int to, int cap, int cost) {
        G[from].push_back(edge(to, cap, cost, G[to].size()));      // 正向边
        G[to].push_back(edge(from, 0, -cost, G[from].size() - 1)); // 反向边
    }

    // 核心求解函数：返回最小费用，flow返回实际流量，limit为流量限制
    int solve(int s, int t, int &flow, int limit = inf) {
        int cost = 0;            // 总费用初始化
        memset(h, 0, sizeof(h)); // 初始化势能数组

        // 主循环：每次寻找一条费用最小的增广路径
        while (limit) {
            // 使用Dijkstra算法寻找最短路径（基于势能优化的费用）
            priority_queue<pair<int, int>, vector<pair<int, int>>,
                           greater<pair<int, int>>>
                Q; // 小顶堆

            fill(d, d + n + 1, inf); // 初始化距离为无穷大
            d[s] = 0;                // 源点距离为0
            Q.emplace(0, s);         // 将源点入队

            while (!Q.empty()) {
                auto now = Q.top();
                Q.pop(); // 取出当前距离最小的节点
                int u = now.second;

                // 如果已有更短路径，跳过
                if (d[u] < now.first)
                    continue;

                // 遍历所有邻接边
                for (int i = 0; i < G[u].size(); ++i) {
                    edge &e = G[u][i];
                    // 计算调整后的边权（确保非负）
                    int w = e.cost + h[u] - h[e.to];
                    // 如果存在剩余容量且可以松弛
                    if (e.cap > 0 && d[e.to] > d[u] + w) {
                        d[e.to] = d[u] + w;       // 更新距离
                        pre[e.to] = u;            // 记录前驱节点
                        num[e.to] = i;            // 记录边的索引
                        Q.emplace(d[e.to], e.to); // 入队新状态
                    }
                }
            }

            if (d[t] == inf)
                break; // 汇点不可达，终止算法

            // 更新势能数组：h[i] += d[i]
            for (int i = 0; i <= n; ++i)
                if (d[i] != inf)
                    h[i] += d[i];

            // 计算本次增广的最大可行流量
            int a = limit; // 初始为允许的最大流量
            for (int u = t; u != s; u = pre[u])
                a = min(a, G[pre[u]][num[u]].cap); // 路径上的最小容量

            limit -= a;       // 减少剩余允许流量
            flow += a;        // 累加总流量
            cost += a * h[t]; // 累加费用（h[t]为路径总费用）

            // 更新残余网络：调整正向边和反向边的容量
            for (int u = t; u != s; u = pre[u]) {
                edge &e = G[pre[u]][num[u]]; // 正向边
                e.cap -= a;                  // 减少正向边容量
                G[u][e.rev].cap += a;        // 增加反向边容量
            }
        }
        return cost; // 返回总费用
    }
} mcmf;

signed main() {
    cin.tie(0)->ios::sync_with_stdio(0);

    int n, m, k = inf, flow = 0, s, t;
    cin >> n >> m >> s >> t; // k是最大流量限制，默认为inf

    mcmf.init(n + 10); // 初始化网络流图

    // 添加所有边
    for (int i = 1; i <= m; ++i) {
        int x, y, c, w;
        cin >> x >> y >> c >> w;
        mcmf.add_edge(x, y, c, w); // 添加容量c，费用w的边
    }

    // 计算并输出结果
    int min_cost = mcmf.solve(s, t, flow, k);
    cout << "MaxFlow: " << flow;
    cout << "MinCost: " << min_cost << endl;

    return 0;
}
