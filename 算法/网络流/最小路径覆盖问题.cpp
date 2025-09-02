/*
给定有向图 $G=(V,E)$ 。设 $P$ 是 $G$ 的一个简单路（顶点不相交）的集合。如果 $V$ 中每个定点恰好在 $P$ 的一条路上，则称 $P$ 是 $G$ 的一个路径覆盖。$P$ 中路径可以从 $V$ 的任何一个定点开始，长度也是任意的，特别地，可以为 $0$。$G$ 的最小路径覆盖是 $G$ 所含路径条数最少的路径覆盖。设计一个有效算法求一个 DAG（有向无环图）$G$ 的最小路径覆盖。

每个点拆为出点和入点，源点连所有出，汇点连所有入
这么做可以将图变为二分图，然后最小路径数=节点数量-最大匹配数。
我们首先将原图用n条路径覆盖，每条路径只经过一个节点。
现在尽量合并更多的路径(即将两个路径通过一条边首尾相连，对应二分图中的一条边)。
可以知道，每合并两条路径，图中的路径覆盖数就会减少1。
所以我们只需要合并尽可能多的路径即可。
这一步骤可以通过跑最大流或者直接二分图最大匹配实现。
*/
//匈牙利 二分图最大匹配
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
const int maxn = 5e5 + 5;

// vector<vector<int>> a(155,vector<int>(155));
vector<int> a[155];
vector<int> p(155), rp(155);
int vis[155];
bool dfs(int x) {
    for (int e : a[x]) {
        if (!vis[e]) {
            vis[e] = true;
            if (rp[e] == 0 || dfs(rp[e])) {
                p[x] = e;
                rp[e] = x;
                return true;
            }
        }
    }
    return false;
}

signed main() {
#ifdef ONLINE_JUDGE
#else
    freopen("../in.txt", "r", stdin);
#endif
    cin.tie(0)->ios::sync_with_stdio(0);
    int n, m;
    cin >> n >> m;
    for (int i = 0; i < m; i++) {
        int u, v;
        cin >> u >> v;
        a[u].pb(v);
    }
    for (int i = 1; i <= n; i++) {
        memset(vis, false, sizeof(vis));
        dfs(i);
    }
    
    int ans = 0;
    for (int i = 1; i <= n; i++) {
        if (rp[i] == 0) {
            ans++;
            int j = i;
            while (j != 0) {
                cout << j << " ";
                j = p[j];
            }
            cout << endl;
        }
    }
    cout << ans;
    return 0;
}
