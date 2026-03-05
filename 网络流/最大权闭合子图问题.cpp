/*
P2762 太空飞行计划问题 
选择实验和仪器使得净收益最大（实验收益总和 - 仪器费用总和）
实验需要依赖特定仪器，选择实验必须选择其依赖的所有仪器

源点连所有实验，容量为收益；实验连接对应仪器，容量为无穷；所有仪器连汇点，容量为费用（注意是正权）。这是一个非常符合常理的建图方式，但为什么这样建图能求出结果呢？
最大流不好理解，可以先考虑最小割。由于实验到仪器的边容量为无穷，所以最小割不可能在中间，只可能在s到实验或仪器到t的边上。
最小割如果在s-实验之间，说明这个实验不需要选，如果在仪器到t之间的边上，说明这个仪器需要选择。最后所有实验的总收益减去最大流得到的就是利润。
*/
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
#define endl '\n'
#define pb push_back
#define pii pair<int, int>
#define FU(i, a, b) for (int i = (a); i <= (b); ++i)
#define FD(i, a, b) for (int i = (a); i >= (b); --i)

const int inf = 1e18;      // 表示无穷大的容量
const int maxn = 1e5 + 10; // 最大节点数
vector<int> ans1, ans2;
struct edge {};
struct Dinic {} dinic;
int w[55], c[55];
signed main() {
#ifdef ONLINE_JUDGE
#else
    freopen("../in.txt", "r", stdin);
#endif
    int sum = 0;
    dinic.init(200);
    int m, n, s = 101, t = 102;
    cin >> m >> n;
    for (int i = 1; i <= m; i++) { // 实验51-100
        cin >> w[i];
        sum += w[i];
        dinic.addedge(s, i + 50, w[i]);
        char tools[10000];
        memset(tools, 0, sizeof tools);
        cin.getline(tools, 10000);
        int ulen = 0, tool;
        while (sscanf(tools + ulen, "%d", &tool) == 1) // 之前已经用scanf读完了赞助商同意支付该实验的费用
        { // tool是该实验所需仪器的其中一个
            dinic.addedge(i + 50, tool, inf);
            // 这一行，你可以将读进来的编号进行储存、处理，如连边。
            if (tool == 0)
                ulen++;
            else {
                while (tool) {
                    tool /= 10;
                    ulen++;
                }
            }
            ulen++;
        }
    }
    for (int i = 1; i <= n; i++) {
        cin >> c[i];
        dinic.addedge(i, t, c[i]);
    }

    int maxflow = dinic.Maxflow(s, t);
    dinic.getans();
    for (int e : ans1)
        cout << e << " ";
    cout << endl;
    for (int e : ans2)
        cout << e << " ";
    cout << endl;
    cout << sum - maxflow << endl;

    return 0;
}
