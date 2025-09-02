/* 
Tarjan离线LCA算法，适用Q较大、时间复杂度：O(n + Q)
*/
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
const int INF = 0x3f3f3f3f;

// 并查集结构体（支持路径压缩和按秩合并）
struct UnionFind {
    vector<int> parent, rank, ancestor;
    UnionFind(int n) {
        parent.resize(n + 1);
        rank.resize(n + 1, 0);
        ancestor.resize(n + 1);
        FU(i, 0, n) parent[i] = ancestor[i] = i; // 初始化
    }
    int find(int u) {
        return parent[u] == u ? u : parent[u] = find(parent[u]); // 路径压缩
    }
    void unite(int u, int v) {
        u = find(u), v = find(v);
        if (u == v) return;
        if (rank[u] < rank[v]) parent[u] = v; // 按秩合并
        else {
            parent[v] = u;
            if (rank[u] == rank[v]) rank[u]++;
        }
    }
};

// Tarjan算法核心函数
void tarjan(int u, int p, vector<vector<int>>& tree, vector<vector<pii>>& queries,
            vector<bool>& visited, UnionFind& uf, vector<int>& ans) {
    visited[u] = true; // 标记当前节点已访问
    
    // 递归处理所有子节点
    for (int v : tree[u]) {
        if (v != p) { // 避免回溯到父节点
            tarjan(v, u, tree, queries, visited, uf, ans);
            uf.unite(u, v); // 合并子树到当前节点
            uf.ancestor[uf.find(u)] = u; // 更新集合的祖先为当前节点
        }
    }
    
    // 处理与当前节点相关的查询
    for (auto [v, idx] : queries[u]) {
        if (!visited[v] || ans[idx] != -1) continue; // 跳过未访问或已处理的查询
        ans[idx] = uf.ancestor[uf.find(v)]; // 记录LCA结果
    }
}

signed main() {
    cin.tie(0)->ios::sync_with_stdio(0);
    int n, m, s;
    cin >> n >> m >> s; // 节点数、查询数、根节点
    
    // 构建树结构
    vector<vector<int>> tree(n + 1);
    FU(i, 1, n - 1) {
        int u, v;
        cin >> u >> v;
        tree[u].pb(v);
        tree[v].pb(u);
    }
    
    // 存储查询（每个查询存储两次）
    vector<vector<pii>> queries(n + 1);
    vector<int> ans(m, -1); // 答案数组初始化为-1
    FU(i, 0, m - 1) {
        int a, b;
        cin >> a >> b;
        queries[a].pb({b, i}); // 在a处存储查询(b, i)
        queries[b].pb({a, i}); // 在b处存储查询(a, i)
    }
    
    // 初始化访问数组和并查集
    vector<bool> visited(n + 1, false);
    UnionFind uf(n);
    
    // 从根节点开始执行Tarjan算法
    tarjan(s, -1, tree, queries, visited, uf, ans);
    
    // 输出所有查询结果
    for (int x : ans) cout << x << endl;
    
    return 0;
}