// 树上启发式合并 对于树中的每个节点，求其子树中出现次数最多的颜色值的和。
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
const int maxn = 1e5 + 5, MAXN = maxn;

int n;                // 节点数量
int c[maxn];          // 每个节点的颜色值
int hc[maxn];         // 存储每个节点的重儿子（heavy child）
int cs[maxn];         // 存储每个节点的子树大小（subtree size）
vector<int> ed[maxn]; // 树的邻接表表示

int cnt[maxn]; // 颜色计数器，记录每种颜色出现的次数
int ans[maxn]; // 存储每个节点的答案
int sum, Mx;   // sum - 当前出现次数最多的颜色值之和，Mx - 当前最大出现次数

// 预处理函数：计算子树大小和重儿子
void predfs(int x, int f) { // x-当前节点，f-父节点
    cs[x] = 1;              // 初始化子树大小为1（包含自身）
    int ms = 0;             // 记录最大子树大小

    // 遍历所有子节点
    for (int e : ed[x]) {
        if (e == f)
            continue; // 跳过父节点

        predfs(e, x);   // 递归处理子节点
        cs[x] += cs[e]; // 累加子树大小

        // 更新重儿子：选择子树最大的子节点作为重儿子
        if (cs[e] > ms) {
            ms = cs[e];
            hc[x] = e;
        }
    }
}

// 添加/删除节点颜色计数的函数
void add(int x, int f, int val, int h) {
    // val: +1表示添加，-1表示删除
    // h: 需要跳过的重儿子节点（避免重复处理）

    cnt[c[x]] += val; // 更新当前节点颜色的计数

    // 更新最大出现次数和对应的颜色和
    if (cnt[c[x]] > Mx) {
        Mx = cnt[c[x]]; // 更新最大出现次数
        sum = c[x];     // 重置颜色和为当前颜色
    } else if (cnt[c[x]] == Mx) {
        sum += c[x]; // 如果出现次数相同，累加颜色值
    }

    // 递归处理所有子节点（除了要跳过的重儿子）
    for (int e : ed[x]) {
        if (e == f || e == h)
            continue;
        add(e, x, val, h);
    }
}

// 主要的DSU on Tree算法实现
void dfs(int x, int f, bool kp) {
    // kp: keep - 是否保留当前子树的计数信息

    // 1. 先递归处理所有轻儿子（非重儿子）
    for (int e : ed[x]) {
        if (e == f || e == hc[x])
            continue;
        dfs(e, x, 0); // 处理轻儿子，不保留信息（kp=0）
    }

    // 2. 处理重儿子（最后处理，保留信息）
    if (hc[x]) {
        dfs(hc[x], x, 1); // 处理重儿子，保留信息（kp=1）
    }

    // 3. 添加当前节点和所有轻子树的信息
    add(x, f, 1, hc[x]); // 添加当前节点和轻子树，跳过重儿子（因为已经处理过）

    ans[x] = sum; // 记录当前节点的答案

    // 4. 如果是轻儿子，需要清理计数信息（为父节点做准备）
    if (!kp) {
        add(x, f, -1, -1); // 删除整个子树的信息
        sum = 0, Mx = 0;   // 重置全局变量
    }
}

void solve() {
    cin >> n;
    // 读取每个节点的颜色
    for (int i = 1; i <= n; i++) {
        cin >> c[i];
    }
    // 构建树的邻接表
    for (int i = 1; i < n; i++) {
        int u, v;
        cin >> u >> v;
        ed[u].pb(v);
        ed[v].pb(u);
    }

    // 预处理：计算子树大小和重儿子
    predfs(1, 0);
    // 执行DSU on Tree算法
    dfs(1, 0, 0);

    // 输出每个节点的答案
    for (int i = 1; i <= n; i++) {
        cout << ans[i] << " ";
    }
}

signed main() {
#ifndef ONLINE_JUDGE
    freopen("../in.txt", "r", stdin);
#endif
    cin.tie(0)->ios::sync_with_stdio(0);
    int T = 1;
    // cin >> T;
    while (T--) {
        solve();
    }
    return 0;
}