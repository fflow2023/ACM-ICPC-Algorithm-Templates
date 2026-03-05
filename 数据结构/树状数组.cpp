#include <bits/stdc++.h>
using namespace std;

#define lowbit(x) ((x) & (-x))  // 获取x的最低有效位

namespace Fenwick_Tree_1D {//一维树状数组
    const int MAXN = 110000;
    int C[MAXN], n;

    // 初始化树状数组大小
    void init(int size) {
        n = size;
        memset(C, 0, sizeof(C));
    }

    // 单点更新：在位置x增加d
    void add(int x, int d) {
        for (; x <= n; x += lowbit(x))
            C[x] += d;
    }

    // 前缀和查询：求[1,x]的和
    int sum(int x) {
        int res = 0;
        for (; x > 0; x -= lowbit(x))
            res += C[x];
        return res;
    }

    // 区间和查询：求[l,r]的和
    int range_sum(int l, int r) {
        return sum(r) - sum(l - 1);
    }
}

namespace Fenwick_Tree_2D {//二维树状数组
    const int MAXN = 1100;
    int C[MAXN][MAXN], n, m;

    // 初始化二维树状数组大小
    void init(int row, int col) {
        n = row, m = col;
        memset(C, 0, sizeof(C));
    }

    // 单点更新：在(x,y)增加d
    void add(int x, int y, int d) {
        for (int i = x; i <= n; i += lowbit(i))
            for (int j = y; j <= m; j += lowbit(j))
                C[i][j] += d;
    }

    // 前缀和查询：求(1,1)到(x,y)的和
    int sum(int x, int y) {
        int res = 0;
        for (int i = x; i > 0; i -= lowbit(i))
            for (int j = y; j > 0; j -= lowbit(j))
                res += C[i][j];
        return res;
    }

    // 矩形区域和查询：求(x1,y1)到(x2,y2)的和
    int range_sum(int x1, int y1, int x2, int y2) {
        return sum(x2, y2) - sum(x1-1, y2) - sum(x2, y1-1) + sum(x1-1, y1-1);
    }
}

int main() {
    // 二维树状数组使用示例
    Fenwick_Tree_2D::init(100, 100);  // 初始化100x100的二维数组
    Fenwick_Tree_2D::add(3, 5, 20);   // (3,5)位置加20
    Fenwick_Tree_2D::add(1, 1, 15);   // (1,1)位置加15
    cout << "Sum of (1,1)-(5,5): " << Fenwick_Tree_2D::range_sum(1, 1, 5, 5) << endl;
    return 0;
}

/*三维树状数组实现立方体区域查询和点更新
时间复杂度：O(log n * log m * log h) 每次操作
空间复杂度：O(n*m*h)*/
#include <bits/stdc++.h>
using namespace std;

const int MAXN = 101; // 最大维度限制

int n, m, h, q; // 立方体维度(n×m×h)和查询次数
long long bit[MAXN][MAXN][MAXN]; // 三维树状数组

// 单点更新操作
void update(int x, int y, int z, long long val) {
    for (int i = x; i <= n; i += i & -i) // x维度lowbit跳跃
        for (int j = y; j <= m; j += j & -j) // y维度lowbit跳跃
            for (int k = z; k <= h; k += k & -k) // z维度lowbit跳跃
                bit[i][j][k] += val; // 更新立方体节点
}

// 前缀和查询(1,1,1)到(x,y,z)的和
long long query(int x, int y, int z) {
    long long sum = 0;
    for (int i = x; i > 0; i -= i & -i)
        for (int j = y; j > 0; j -= j & -j)
            for (int k = z; k > 0; k -= k & -k)
                sum += bit[i][j][k];
    return sum;
}

// 立方体区域和查询（通过容斥原理）
long long cube_sum(int x1, int y1, int z1, int x2, int y2, int z2) {
    return query(x2, y2, z2)- query(x1-1, y2, z2) - query(x2, y1-1, z2) - query(x2, y2, z1-1) + query(x1-1, y1-1, z2) + query(x1-1, y2, z1-1) + query(x2, y1-1, z1-1) - query(x1-1, y1-1, z1-1);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n >> m >> h >> q;
    while (q--) {
        int opt, x1, y1, z1, x2, y2, z2;
        long long v;
        cin >> opt;
        if (opt == 1) { // 点更新操作
            cin >> x1 >> y1 >> z1 >> v;
            update(x1, y1, z1, v);
        } else if (opt == 2) { // 区域查询操作
            cin >> x1 >> y1 >> z1 >> x2 >> y2 >> z2;
            cout << cube_sum(x1, y1, z1, x2, y2, z2) << endl;
        }
    }
    return 0;
}