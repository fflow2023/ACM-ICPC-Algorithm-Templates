/* 欧拉路径（回路）求解算法：Hierholzer算法 时间复杂度：O(n + m)
1. 无向图有欧拉路径的充要条件是：图联通且至多有两个奇点。
   若不存在奇点，则有欧拉回路。
2. 有向图有欧拉路径的充要条件是：至多有两个点的入度不等于出度，
   且必须是一个点的出度比入度大1（起点），一个点的入度比出度大1（终点），
   且忽略边的方向后图必须连通。*/
#include <bits/stdc++.h>
using namespace std;
const int maxn = 110000;
int t, n, m;

namespace direct_graph {
//若有多组数据应将G和result清空，调用完euler之后G中的边会被删除
vector<int> G[maxn];           // 邻接表存储图
vector<pair<int, int>> result; // 存储欧拉路径结果（边序列）

// DFS遍历寻找欧拉路径
void dfs(int x) {
    while (G[x].size()) {
        auto y = G[x].back();      // 取最后一条边
        G[x].pop_back();           // 删除已访问边
        dfs(y);                    // 递归访问
        result.emplace_back(x, y); // 递归返回后记录边
    }
}

// 检查并构建欧拉回路
bool euler(int s) {
    dfs(s);
    reverse(result.begin(), result.end()); // 反转得到正确顺序

    // 验证结果：边数匹配且构成回路
    if (result.size() != m || (result.size() && result.back().second != s))
        return false; //若只要求有欧拉道路则：if (result.size() != m) return false;

    // 验证路径连续性
    for (int i = 1; i < result.size(); ++i)
        if (result[i - 1].second != result[i].first)
            return false;
    return true;
}

// 主求解函数
void solve() {
    multimap<pair<int, int>, int> id; // 边到编号的映射
    for (int i = 1; i <= m; ++i) {
        int x, y;
        scanf("%d %d", &x, &y);
        G[x].push_back(y);              // 添加有向边
        id.emplace(make_pair(x, y), i); // 记录边编号
    }

    int s = 1;
    while (G[s].empty() && s <= n)
        s++; // 寻找起始点

    if (!euler(s)) {
        puts("NO"); // 无欧拉回路
    } else {
        puts("YES");
        for (auto pr : result) {
            int x = pr.first, y = pr.second;
            auto iter = id.find({x, y}); // 查找边编号
            printf("%d ", iter->second);
            id.erase(iter); // 删除已使用边
        }
    }
}
} // namespace direct_graph

namespace undirect_graph {// 无向图欧拉路径求解
//若有多组数据应将G和result清空，调用完euler之后G中的边会被删除
multiset<int> G[maxn];         // 使用multiset支持快速删除
vector<pair<int, int>> result; // 存储欧拉路径结果

// DFS遍历寻找欧拉路径
void dfs(int x) {
    while (G[x].size()) {
        auto iter = G[x].begin();
        auto y = *iter;            // 取最小邻居（保证字典序）
        G[x].erase(iter);          // 删除当前端点的边
        G[y].erase(G[y].find(x));  // 删除另一端点的边
        dfs(y);                    // 递归访问
        result.emplace_back(x, y); // 记录边
    }
}

// 检查并构建欧拉回路
bool euler(int s) {
    dfs(s);
    reverse(result.begin(), result.end()); // 反转得到正确顺序

    // 验证结果：边数匹配且构成回路
    if (result.size() != m || (result.size() && result.back().second != s))
        return false; //若只要求有欧拉道路则：if (result.size() != m) return false;

    // 验证路径连续性
    for (int i = 1; i < result.size(); ++i)
        if (result[i - 1].second != result[i].first)
            return false;
    return true;
}

// 主求解函数
void solve() {
    multimap<pair<int, int>, int> id; // 边到编号的映射
    for (int i = 1; i <= m; ++i) {
        int x, y;
        scanf("%d %d", &x, &y);
        G[x].insert(y); // 添加无向边
        G[y].insert(x);
        id.emplace(make_pair(x, y), i); // 记录边编号
    }

    int s = 1;
    while (G[s].empty() && s <= n)
        s++; // 寻找起始点

    if (!euler(s)) {
        puts("NO"); // 无欧拉回路
    } else {
        puts("YES");
        for (auto pr : result) {
            int x = pr.first, y = pr.second;
            auto iter = id.find({x, y}); // 尝试查找正向边
            if (iter == id.end()) {
                iter = id.find({y, x});       // 查找反向边
                printf("%d ", -iter->second); // 输出负号表示反向
            } else {
                printf("%d ", iter->second); // 输出正向边
            }
            id.erase(iter); // 删除已使用边
        }
    }
}
} // namespace undirect_graph

int main() {//uoj 117
	//freopen("in.txt", "r", stdin);
    scanf("%d %d %d", &t, &n, &m);
    if (t == 2) { // 有向图
        direct_graph::solve();
    } else { // 无向图
        undirect_graph::solve();
    }
    return 0;
}