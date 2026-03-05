/*找倍数  扩展线段树
题目大意：维护数列，支持区间加值和查询区间内y的倍数的个数（y是m的因子）
解法：线段树维护模m的余数分布，区间加转化为模m的平移
*/
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
#define endl '\n'
#define pb push_back
#define pii pair<int, int>
#define FU(i, a, b) for (int i = (a); i <= (b); ++i)
#define FD(i, a, b) for (int i = (a); i >= (b); --i)
const int MOD = 1e9 + 7;
const int INF = 0x3f3f3f3f;
const int maxn = 1e5 + 5, MAXN = maxn;
const int maxm = 50; // m的最大值，设为50
int n, m, q;        // n: 数组长度, m: 模数, q: 操作次数
int a[maxn];        // 初始数组

// 线段树节点结构体
struct node {
    int lz = 0;         // 懒标记，记录该区间需要整体加的值（模m意义下）
    int l, r;           // 节点代表的区间[l, r]
    int cnt[maxm] = {}; // cnt[i]：区间内模m余i的数的个数
} tr[4 * maxn];         // 线段树数组

// 向上合并左右子树的信息
void pushup(int p) {
    // 将左右子树的余数数组按位置相加
    for (int i = 0; i < maxm; i++) {
        tr[p].cnt[i] = tr[2 * p].cnt[i] + tr[2 * p + 1].cnt[i];
    }
}

// 对节点p施加一个值为x的加法操作（模m意义下）
void apply(int p, int x) {
    x %= m; // 取模，确保x在[0, m-1]范围内
    if (x == 0) return; // 平移0个单位等于不变，直接返回

    // 临时数组，用于存储平移后的余数分布
    int tcnt[maxm] = {};
    // 遍历原余数数组，计算每个余数i平移x后的新余数j=(i+x)%m
    for (int i = 0; i < m; i++) {
        int j = (i + x) % m;
        tcnt[j] += tr[p].cnt[i];
    }
    // 将平移后的余数分布复制回节点p
    memcpy(tr[p].cnt, tcnt, sizeof(int) * m);
    // 更新懒标记（模m意义下累加）
    tr[p].lz = (tr[p].lz + x) % m;
}

// 下传懒标记
void pushdown(int p) {
    if (tr[p].lz) {
        // 非叶子节点才需要下传
        if (tr[p].l != tr[p].r) {
            apply(2 * p, tr[p].lz);   // 下传给左儿子
            apply(2 * p + 1, tr[p].lz); // 下传给右儿子
        }
        tr[p].lz = 0; // 清空当前节点的懒标记
    }
}

// 构建线段树
void build(int p, int l, int r) {
    tr[p].l = l;
    tr[p].r = r;
    tr[p].lz = 0;
    // 初始化余数数组为0
    memset(tr[p].cnt, 0, sizeof(tr[p].cnt));
    if (l == r) {
        // 叶子节点：将a[l]模m的余数位置置1
        tr[p].cnt[(a[l] % m)] = 1;
        return;
    }
    int mid = (l + r) / 2;
    build(2 * p, l, mid);      // 构建左子树
    build(2 * p + 1, mid + 1, r); // 构建右子树
    pushup(p); // 合并左右子树信息
}

// 区间加操作：给区间[l, r]中的每个数加上x
void add(int p, int l, int r, int x) {
    // 如果x是m的倍数，则余数不变，直接返回
    if (x % m == 0)
        return;
    // 当前节点区间完全包含在待更新区间内
    if (l <= tr[p].l && tr[p].r <= r) {
        apply(p, x); // 直接对当前节点施加加法操作
        return;
    }
    pushdown(p); // 下传懒标记
    int mid = (tr[p].l + tr[p].r) / 2;
    if (mid >= l) {
        add(2 * p, l, r, x); // 递归更新左子树
    }
    if (mid < r) {
        add(2 * p + 1, l, r, x); // 递归更新右子树
    }
    pushup(p); // 更新当前节点信息
}

// 区间查询操作：查询区间[l, r]中是y的倍数的数的个数
int ask(int p, int l, int r, int y) {
    // 当前节点区间完全包含在查询区间内
    if (l <= tr[p].l && tr[p].r <= r) {
        int sum = 0;
        // 遍历所有y的倍数（0, y, 2y, ...），累加对应余数的个数
        for (int i = 0; i < m; i += y) {
            sum += tr[p].cnt[i];
        }
        return sum;
    }
    pushdown(p); // 下传懒标记
    int mid = (tr[p].l + tr[p].r) / 2;
    int res = 0;
    if (mid >= l) {
        res += ask(2 * p, l, r, y); // 递归查询左子树
    }
    if (mid < r) {
        res += ask(2 * p + 1, l, r, y); // 递归查询右子树
    }
    return res;
}

signed main() {
#ifndef ONLINE_JUDGE
    freopen("../in.txt", "r", stdin);
#endif
    cin.tie(0)->ios::sync_with_stdio(0);
    cin >> n >> q >> m; // 输入数组长度、操作次数和模数
    FU(i, 1, n) {
        cin >> a[i]; // 输入初始数组
    }
    build(1, 1, n); // 构建线段树
    while (q--) {
        int op, l, r, y;
        cin >> op >> l >> r >> y; // 输入操作类型和参数
        if (op == 1) {
            add(1, l, r, y); // 区间加操作
        } else {
            // 查询操作：输出区间内y的倍数的个数
            cout << ask(1, l, r, y) << endl;
        }
    }
    return 0;
}
/* 题目：开关（P3870 [TJOI2009]）
 * 题意：有n盏灯（初始关闭），m次操作。操作有两种：
 *       0: 将区间[a, b]内的灯的状态取反（开变关，关变开）
 *       1: 查询区间[a, b]内开着的灯的数目
 * 解法：线段树
 *       每个节点维护：
 *          - 区间内开着的灯的数目（即区间和，开着的灯记为1，关闭记为0）
 *          - 懒标记：表示该区间被取反的次数（模2意义下）
 *       区间取反操作：
 *          - 开着的灯的数量变为（区间长度 - 当前开着的灯数）
 *          - 懒标记：取反（即加1模2）
 */

#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
#define endl '\n'
#define pb push_back
#define pii pair<int, int>
#define FU(i, a, b) for (int i = (a); i <= (b); ++i)
#define FD(i, a, b) for (int i = (a); i >= (b); --i)
const int MOD = 1e9 + 7;
const int INF = 0x3f3f3f3f;
const int maxn = 1e5 + 5, MAXN = maxn;

int n, m; // n: 灯的数量, m: 操作数量

// 线段树节点结构体
struct node {
    int l, r;    // 区间范围
    int sum = 0; // 区间内开着的灯的数目
    int tag = 0; // 懒标记：0表示无取反操作，1表示有一次取反操作（模2）
} tr[4 * maxn];  // 线段树数组

// 向上合并左右子树的信息
void pushup(int p) { tr[p].sum = tr[2 * p].sum + tr[2 * p + 1].sum; }

// 对节点p施加一次取反操作
void apply(int p) {
    // 取反后开灯数 = 区间长度 - 原开灯数
    tr[p].sum = (tr[p].r - tr[p].l + 1) - tr[p].sum;
    tr[p].tag ^= 1; // 懒标记取反（模2意义下，异或1即可）
}

// 下传懒标记
void pushdown(int p) {
    if (tr[p].tag) {
        // 非叶子节点才需要下传
        if (tr[p].l != tr[p].r) {
            apply(2 * p);     // 左儿子取反
            apply(2 * p + 1); // 右儿子取反
        }
        tr[p].tag = 0; // 清空当前节点的懒标记
    }
}

// 构建线段树
void build(int p, int l, int r) {
    tr[p].l = l;
    tr[p].r = r;
    tr[p].sum = 0; // 初始所有灯关闭
    tr[p].tag = 0;
    if (l == r) {
        return; // 叶子节点初始为0（关闭）
    }
    int mid = (l + r) / 2;
    build(2 * p, l, mid);         // 构建左子树
    build(2 * p + 1, mid + 1, r); // 构建右子树
    pushup(p); // 合并左右子树信息（初始全0，所以这里其实可以省略）
}

// 区间取反操作：将区间[l, r]内的灯取反
void modify(int p, int l, int r) {
    // 当前节点区间完全包含在待更新区间内
    if (l <= tr[p].l && tr[p].r <= r) {
        apply(p); // 直接对当前节点施加取反操作
        return;
    }
    pushdown(p); // 下传懒标记
    int mid = (tr[p].l + tr[p].r) / 2;
    if (l <= mid) {
        modify(2 * p, l, r); // 递归更新左子树
    }
    if (r > mid) {
        modify(2 * p + 1, l, r); // 递归更新右子树
    }
    pushup(p); // 更新当前节点信息
}

// 区间查询操作：查询区间[l, r]内开着的灯的数目
int query(int p, int l, int r) {
    // 当前节点区间完全包含在查询区间内
    if (l <= tr[p].l && tr[p].r <= r) {
        return tr[p].sum;
    }
    pushdown(p); // 下传懒标记
    int mid = (tr[p].l + tr[p].r) / 2;
    int res = 0;
    if (l <= mid) {
        res += query(2 * p, l, r); // 递归查询左子树
    }
    if (r > mid) {
        res += query(2 * p + 1, l, r); // 递归查询右子树
    }
    return res;
}

signed main() {
#ifndef ONLINE_JUDGE
    freopen("../in.txt", "r", stdin);
#endif
    cin.tie(0)->ios::sync_with_stdio(0);
    cin >> n >> m;  // 输入灯的数量和操作数量
    build(1, 1, n); // 构建线段树，区间[1, n]
    while (m--) {
        int op, a, b;
        cin >> op >> a >> b; // 输入操作类型和区间
        if (op == 0) {
            modify(1, a, b); // 区间取反操作
        } else {
            // 查询操作：输出区间内开着的灯的数目
            cout << query(1, a, b) << endl;
        }
    }
    return 0;
}