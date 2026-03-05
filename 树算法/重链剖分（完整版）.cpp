/*
1.	如果权值在边上的话，则先将权值压到深度大的点上，再建立线段树。
2.	结点x的子树对应的DFS序区间为[id[x], id[x] + siz[x] - 1]。
*/
#include <bits/stdc++.h>
#define lc t[p].lchild // 左子节点宏定义
#define rc t[p].rchild // 右子节点宏定义
typedef long long ll;
using namespace std;
int mod = 1e9 + 7;
const int maxn = 110000;
int cur, root,
    dfn; // cur: 线段树节点计数器, root: 线段树根节点, dfn: DFS序计数器
int dep[maxn], siz[maxn], pa[maxn], id[maxn], son[maxn],
    top[maxn];               // 树链剖分相关数组
int val[maxn], A[maxn], ans; // val: DFS序上的权值, A: 原始权值, ans: 查询结果
vector<int> G[maxn];         // 图的邻接表

// 线段树节点结构体
struct segment {
    int l, r;           // 区间左右端点
    int lchild, rchild; // 左右子节点指针
    int sum, add;       // 区间和，懒标记
} t[maxn * 4];

// 维护节点信息（上传）
inline void maintain(int p) { t[p].sum = (t[lc].sum + t[rc].sum) % mod; }

// 打标记函数
inline void mark(int p, int addv) {
    if (addv) {
        t[p].add = (t[p].add + addv) % mod;                                   // 累加懒标记
        t[p].sum = (t[p].sum + (ll)addv * (t[p].r - t[p].l + 1) % mod) % mod; // 更新区间和
    }
}

// 下传标记（下推）
inline void pushdown(int p) {
    mark(lc, t[p].add);
    mark(rc, t[p].add);
    t[p].add = 0; // 清空当前节点标记
}

// 构建线段树
int build(int L, int R) {
    int p = ++cur; // 新节点编号
    t[p].l = L;
    t[p].r = R;
    t[p].add = 0;

    if (L == R) {        // 叶子节点
        mark(p, val[L]); // 初始赋值
    } else {
        int mid = (L + R) >> 1;
        lc = build(L, mid);     // 递归构建左子树
        rc = build(mid + 1, R); // 递归构建右子树
        maintain(p);            // 维护区间和
    }
    return p;
}

// 区间更新
void update(int p, int L, int R, int v) {
    v %= mod;
    if (L <= t[p].l && R >= t[p].r) { // 完全覆盖
        mark(p, v);                   // 直接打标记
    } else {
        pushdown(p); // 下传标记
        int mid = (t[p].l + t[p].r) >> 1;
        if (L <= mid)
            update(lc, L, R, v);
        if (R > mid)
            update(rc, L, R, v);
        maintain(p); // 更新后维护
    }
}

// 区间查询
void query(int p, int L, int R) {
    if (L <= t[p].l && R >= t[p].r) { // 完全覆盖
        ans += t[p].sum;              // 直接累加
        ans %= mod;
    } else {
        pushdown(p); // 下传标记
        int mid = (t[p].l + t[p].r) >> 1;
        if (L <= mid)
            query(lc, L, R);
        if (R > mid)
            query(rc, L, R);
    }
}

// 第一次DFS：计算深度、子树大小、父节点、重儿子
void dfs1(int x, int fa, int d) {
    dep[x] = d; // 深度
    siz[x] = 1; // 子树大小（包含自身）
    son[x] = 0; // 重儿子初始为0
    pa[x] = fa; // 父节点

    for (auto y : G[x])
        if (y != fa) {
            dfs1(y, x, d + 1);
            siz[x] += siz[y];         // 累加子树大小
            if (siz[son[x]] < siz[y]) // 找到重儿子
                son[x] = y;
        }
}

// 第二次DFS：进行重链剖分，计算DFS序和链顶
void dfs2(int x, int tp) {
    top[x] = tp;   // 当前节点所在重链的顶端
    id[x] = ++dfn; // DFS序编号

    if (son[x]) // 优先遍历重儿子，保证重链连续
        dfs2(son[x], tp);

    for (auto y : G[x])
        if (y != pa[x] && y != son[x]) // 遍历轻儿子
            dfs2(y, y);                // 轻儿子作为新链的顶端
}

// 查询路径(x,y)上的权值和
int ask(int x, int y) {
    ::ans = 0;                         // 使用全局作用域的ans变量
    while (top[x] != top[y]) {         // 不在同一条重链上
        if (dep[top[x]] < dep[top[y]]) // 让深度大的向上跳
            swap(x, y);
        query(root, id[top[x]], id[x]); // 查询当前重链段
        x = pa[top[x]];                 // 跳到链顶的父节点
    }

    // 现在x,y在同一条重链上
    if (dep[x] > dep[y])
        swap(x, y);
    query(root, id[x], id[y]); // 查询剩余部分
    return ans;
}

// 更新路径(x,y)上的权值
void add(int x, int y, int v) {
    while (top[x] != top[y]) {
        if (dep[top[x]] < dep[top[y]])
            swap(x, y);
        update(root, id[top[x]], id[x], v);
        x = pa[top[x]];
    }

    if (dep[x] > dep[y])
        swap(x, y);
    update(root, id[x], id[y], v);
}

// 更新以x为根结点的子树，所有节点权值增加v
void update_subtree(int x, int v) {
    // 子树在DFS序中的区间为 [id[x], id[x] + siz[x] - 1]
    update(root, id[x], id[x] + siz[x] - 1, v);
}

// 查询以x为根结点的子树的权值和
int query_subtree(int x) {
    ::ans = 0;
    // 子树在DFS序中的区间为 [id[x], id[x] + siz[x] - 1]
    query(root, id[x], id[x] + siz[x] - 1);
    return ans;
}

// 查询x和y的最近公共祖先
int lca(int x, int y) {
    while (top[x] != top[y]) { // 不在同一条重链上
        if (dep[top[x]] < dep[top[y]])
            swap(x, y);
        x = pa[top[x]]; // 深度大的节点向上跳
    }
    // 现在x,y在同一条重链上，深度较小的就是LCA
    return dep[x] < dep[y] ? x : y;
}

int main() {
    int n, m, r; // n个结点 m个查询 r为树根
    cin >> n >> m >> r >> mod;
    // 读入每个节点的初始权值
    for (int i = 1; i <= n; i++) {
        cin >> A[i];
    }

    // 建图
    for (int i = 1; i < n; i++) {
        int u, v;
        cin >> u >> v;
        G[u].push_back(v);
        G[v].push_back(u);
    }

    cur = dfn = siz[0] = 0; // 初始化计数器
    dfs1(r, -1, 1);         // 第一次DFS
    dfs2(r, r);             // 第二次DFS

    // 将原始权值映射到DFS序上
    for (int i = 1; i <= n; ++i)
        val[id[i]] = A[i] % mod;

    ::root = build(1, n); // 构建线段树

    while (m--) {
        int op, x, y, v;
        cin >> op;
        if (op == 1) { // 路径更新
            cin >> x >> y >> v;
            add(x, y, v);
        } else if (op == 2) { // 路径查询
            cin >> x >> y;
            cout << ask(x, y) % mod << endl;
        } else if (op == 3) { // 子树更新
            cin >> x >> v;
            update_subtree(x, v);
        } else if (op == 4) { // 子树查询
            cin >> x;
            cout << query_subtree(x) % mod << endl;
        } else if (op == 5) { // 查询LCA
            cin >> x >> y;
            cout << lca(x, y) << endl;
        }
    }
    return 0;
}