/* 
判断多个区间是否有重叠的算法，使用set维护不相交区间集合
时间复杂度：O(nlogn)，每个区间最多被插入和删除一次，set操作都是O(logn)
*/
#include <bits/stdc++.h>
#define endl '\n'
#define int long long
typedef long long ll;
using namespace std;

struct nd {
    int l, r;
    nd(int L = 0, int R = 0) { l = L, r = R; }
    // 重载<运算符，用于判断区间是否不相交
    // 当this.r < other.l时返回true，表示两个区间不相交
    bool operator<(const nd& other) const {
        return r < other.l;
    }
} a[200005];
set<nd> s; // 维护当前不相交的区间集合

signed main() {
    cin.tie(0)->ios::sync_with_stdio(0);
    int n;
    cin >> n;
    for (int i = 1; i <= n; i++) {
        int l, r;
        cin >> l >> r;
        a[i] = nd(l, r);
    }
    int cnt = 0;
    for (int i = 1; i <= n; i++) {
        // 尝试添加后续区间直到不能添加为止
        while (cnt < n && s.find(a[cnt + 1]) == s.end()) {
            s.insert(a[cnt + 1]);
            cnt++;
        }
        cout << cnt << " ";
        s.erase(a[i]); // 移除最早加入的区间
    }
    return 0;
}