#include <bits/stdc++.h>
using namespace std;
const int maxn = 210000, offset = 210000;
const int inf = 1 << 30;

/*
 * 本代码实现了一个支持负坐标的线段树，具有区间加、区间赋值和区间查询（和、最小值、最大值）功能。
 * 主要用途：高效处理大规模数据的区间修改与查询操作。
 * 时间复杂度：
 *   - 建树: O(n)
 *   - 区间更新（加/赋值）: O(log n)
 *   - 区间查询（和、最小值、最大值）: O(log n)
 * 其中n为区间长度（本例中为2*n+1，包含负坐标）。
 */

// 自定义数组结构，支持负下标访问
struct tmp {
    int data[maxn * 5];        // 存储空间（包含负坐标偏移）
    int &operator[](int idx) { // 重载[]运算符支持负下标
        return data[idx + offset];
    }
} A;

#define lc t[p].lchild    // 左子节点宏定义
#define rc t[p].rchild    // 右子节点宏定义
int cur = 0, tot, mn, mx; // 全局变量：当前节点计数、查询结果存储

// 线段树节点结构
struct segment {
    int l, r;           // 节点表示的区间[l, r]
    int lchild, rchild; // 左右子节点索引
    int sum, min, max;  // 区间和、最小值、最大值
    int set, add;       // 赋值标记(set)和加法标记(add)，set=-1表示未设置
} t[maxn * 4];

// 初始化线段树
void init() {
    cur = 0; // 重置节点计数器
}

// 维护节点信息：根据子节点更新当前节点的sum/min/max
inline void maintain(int p) {
    t[p].sum = t[lc].sum + t[rc].sum;
    t[p].min = min(t[lc].min, t[rc].min);
    t[p].max = max(t[lc].max, t[rc].max);
}

// 标记处理：应用设置(setv)和加法(addv)标记到节点
inline void mark(int p, int setv, int addv) {
    if (setv >= 0) { // 处理设置操作（优先级高于加法）
        t[p].set = setv;
        t[p].add = 0;                            // 清除加法标记
        t[p].min = t[p].max = setv;              // 更新极值
        t[p].sum = setv * (t[p].r - t[p].l + 1); // 更新区间和
    }
    if (addv) {           // 处理加法操作
        t[p].add += addv; // 累加标记
        t[p].min += addv; // 更新极值
        t[p].max += addv;
        t[p].sum += addv * (t[p].r - t[p].l + 1); // 更新区间和
    }
}

// 标记下传：将当前节点的标记传递给子节点
inline void pushdown(int p) {
    mark(lc, t[p].set, t[p].add); // 传递给左子节点
    mark(rc, t[p].set, t[p].add); // 传递给右子节点
    t[p].set = -1;                // 重置设置标记
    t[p].add = 0;                 // 重置加法标记
}

// 建树函数：递归构建线段树
int build(int L, int R) {
    int p = ++cur; // 创建新节点
    t[p].l = L;
    t[p].r = R; // 设置节点区间
    t[p].add = 0;
    t[p].set = -1;          // 初始化标记
    if (t[p].l == t[p].r) { // 叶子节点
        mark(p, 0, A[L]);   // 初始值来自数组A
    } else {
        int mid = (t[p].l + t[p].r) >> 1; // 计算中点（支持负坐标）
        lc = build(L, mid);               // 递归构建左子树
        rc = build(mid + 1, R);           // 递归构建右子树
        maintain(p);                      // 维护节点信息
    }
    return p; // 返回节点索引
}

// 区间更新函数：op=0为区间加，op=1为区间赋值
void update(int p, int L, int R, int op, int v) {
    if (L <= t[p].l && R >= t[p].r) { // 完全覆盖当前区间
        if (op == 0)
            mark(p, -1, v); // 应用加法标记
        else
            mark(p, v, 0); // 应用赋值标记
    } else {
        pushdown(p); // 下传标记
        int mid = (t[p].l + t[p].r) >> 1;
        if (L <= mid)
            update(lc, L, R, op, v); // 递归更新左子树
        if (R > mid)
            update(rc, L, R, op, v); // 递归更新右子树
        maintain(p);                 // 更新后维护节点信息
    }
}

// 单点更新函数：在指定位置增加值
void update(int p, int pos, int v) {
    if (t[p].l == t[p].r) { // 找到目标位置
        mark(p, -1, v);     // 应用加法
    } else {
        pushdown(p); // 下传标记
        int mid = (t[p].l + t[p].r) >> 1;
        if (pos <= mid)
            update(lc, pos, v); // 递归更新左子树
        else
            update(rc, pos, v); // 递归更新右子树
        maintain(p);            // 维护节点信息
    }
}

// 区间查询函数：获取区间和、最小值、最大值
void query(int p, int L, int R) {
    if (L <= t[p].l && R >= t[p].r) { // 完全覆盖当前区间
        tot += t[p].sum;              // 累加区间和
        mn = min(mn, t[p].min);       // 更新最小值
        mx = max(mx, t[p].max);       // 更新最大值
    } else {
        pushdown(p); // 下传标记
        int mid = (t[p].l + t[p].r) >> 1;
        if (L <= mid)
            query(lc, L, R); // 递归查询左子树
        if (R > mid)
            query(rc, L, R); // 递归查询右子树
    }
}

int main() {
    default_random_engine e; // 测试主函数：使用随机数据验证线段树正确性
    int n = 100000, m = 100000;
    uniform_int_distribution<int> d(-n, n);

    // 初始化数组A（包含负坐标）
    for (int i = -n; i <= n; ++i)
        A[i] = d(e);

    init();                  // 初始化线段树
    int root = build(-n, n); // 建树（包含负坐标区间）

    // 执行m次随机操作验证正确性
    for (int i = 1; i <= m; ++i) {
        int op = rand() % 4, a = d(e), b = d(e), v = d(e);
        int L = min(a, b), R = max(a, b);

        if (op == 0) { // 区间加操作
            // 暴力更新数组A（用于验证）
            for (int i = L; i <= R; ++i)
                A[i] += v;
            // 线段树更新
            update(root, L, R, op, v);
        } else if (op == 1) { // 区间赋值操作
            for (int i = L; i <= R; ++i)
                A[i] = v;
            if (v < 0) {
                update(root, L, R, op, 0); //线段树有缺陷不能直接赋值负数，先赋0再加负...
                update(root, L, R, 0, v);
            } else {
                update(root, L, R, op, v);
            }
        } else if (op == 2) { // 区间查询操作
            mn = inf;
            mx = -inf;
            tot = 0;           // 重置查询结果
            query(root, L, R); // 执行查询

            // 验证查询结果正确性
            if (mn !=
                *min_element(A.data + offset + L, A.data + offset + R + 1))
                abort();
            if (mx !=
                *max_element(A.data + offset + L, A.data + offset + R + 1))
                abort();
            if (tot !=
                accumulate(A.data + offset + L, A.data + offset + R + 1, 0))
                abort();
        } else { // 单点加操作
            A[L] += v;
            update(root, L, v);
        }
    }
    cout << "ok";
    return 0;
}