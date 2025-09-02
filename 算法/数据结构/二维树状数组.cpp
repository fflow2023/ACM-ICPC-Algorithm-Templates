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

namespace Fenwick_Tree_2D {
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