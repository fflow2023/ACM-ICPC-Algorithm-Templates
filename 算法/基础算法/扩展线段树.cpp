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
const int maxm = 50;
int n, m, q;
int a[maxn];
struct node {
    int lz = 0;
    int l, r;
    int cnt[maxm] = {};
} tr[4 * maxn];

void pushup(int p) {
    for (int i = 0; i < maxm; i++) {
        tr[p].cnt[i] = tr[2 * p].cnt[i] + tr[2 * p + 1].cnt[i];
    }
}

void apply(int p, int x) {
    x %= m;
    int tcnt[maxm] = {};
    for (int i = 0; i < m; i++) {
        int j = (i + x) % m;
        tcnt[j] += tr[p].cnt[i];
    }
    memcpy(tr[p].cnt, tcnt, sizeof(int) * m);
    tr[p].lz = (tr[p].lz + x) % m;
}

void pushdown(int p) {
    if (tr[p].lz) {
        if (tr[p].l != tr[p].r) {
            apply(2 * p, tr[p].lz);
            apply(2 * p + 1, tr[p].lz);
            tr[p].lz = 0;
        }
    }
}

void build(int p, int l, int r) {
    tr[p].l = l;
    tr[p].r = r;
    tr[p].lz = 0;
    memset(tr[p].cnt, 0, sizeof(tr[p].cnt));
    if (l == r) {
        tr[p].cnt[(a[l] % m)] = 1;
        return;
    }
    int mid = (l + r) / 2;
    build(2 * p, l, mid);
    build(2 * p + 1, mid + 1, r);
    pushup(p);
}

void add(int p, int l, int r, int x) {
    if (x % m == 0)
        return;
    if (l <= tr[p].l && tr[p].r <= r) {
        apply(p, x);
        return;
    }
    pushdown(p);
    int mid = (tr[p].l + tr[p].r) / 2;
    if (mid >= l) {
        add(2 * p, l, r, x);
    }
    if (mid < r) {
        add(2 * p + 1, l, r, x);
    }
    pushup(p);
}

int ask(int p, int l, int r, int y) {
    if (l <= tr[p].l && tr[p].r <= r) {
        int sum = 0;
        for (int i = 0; i < m; i += y) {
            sum += tr[p].cnt[i];
        }
        return sum;
    }
    pushdown(p);
    int mid = (tr[p].l + tr[p].r) / 2;
    int res = 0;
    if (mid >= l) {
        res += ask(2 * p, l, r, y);
    }
    if (mid < r) {
        res += ask(2 * p + 1, l, r, y);
    }
    return res;
}

signed main() {
#ifndef ONLINE_JUDGE
    freopen("../in.txt", "r", stdin);
#endif
    cin.tie(0)->ios::sync_with_stdio(0);
    cin >> n >> q >> m;
    FU(i, 1, n) { cin >> a[i]; }
    build(1, 1, n);
    while (q--) {
        int op, l, r, y;
        cin >> op >> l >> r >> y;
        if (op == 1) {
            add(1, l, r, y);
        } else {

            cout << ask(1, l, r, y) << endl;
        }
    }

    return 0;
}
