// 判断两颗树是否同构(重心优化版) 这道题所说的同构是指无根树的，而上面所介绍的方法是针对有根树的。因此只有当根一样时，同构的两棵无根树哈希值才相同。可以通过找重心的方式来优化复杂度。一棵树的重心最多只有两个，只需把以它（们）为根时的哈希值求出来即可。接下来，既可以分别比较这些哈希值，也可以在有一个重心时取它的哈希值作为整棵树的哈希值，有两个时则取其中较小（大）的
#include <bits/stdc++.h>

using ull = unsigned long long;
using Hash2 = std::pair<ull, ull>; // 使用哈希对来表示树的哈希值

constexpr int N = 60, M = 998244353;
const ull mask = std::mt19937_64(time(nullptr))(); // 随机掩码
// 哈希移位函数
ull shift(ull x) {
    x ^= mask;
    x ^= x << 13;
    x ^= x >> 7;
    x ^= x << 17;
    x ^= mask;
    return x;
}

int n;                               // 当前树的节点数
int size[N], weight[N], centroid[2]; // 子树大小、权重、重心数组
std::vector<int> edge[N];            // 邻接表
std::map<Hash2, int> trees;          // 哈希值到树编号的映射

// 寻找树的重心
void getCentroid(int x, int fa) {
    size[x] = 1;   // 当前节点子树大小初始为1
    weight[x] = 0; // 权重初始为0

    // 遍历所有邻接节点
    for (int i : edge[x]) {
        if (i == fa) { // 跳过父节点
            continue;
        }
        getCentroid(i, x);                        // 递归计算子节点
        size[x] += size[i];                       // 累加子树大小
        weight[x] = std::max(weight[x], size[i]); // 更新最大子树大小
    }

    // 计算权重：最大子树大小或剩余部分的大小
    weight[x] = std::max(weight[x], n - size[x]);

    // 如果权重不超过n/2，则认为是重心
    if (weight[x] <= n / 2) {
        int index = centroid[0] != 0; // 判断是第一个还是第二个重心
        centroid[index] = x;
    }
}

// 计算以x为根的子树哈希值
ull getHash(int x, int fa) {
    ull hash = 1; // 基础哈希值
    // 遍历所有子节点，递归计算并累加哈希值
    for (int i : edge[x]) {
        if (i == fa) {
            continue;
        }
        hash += shift(getHash(i, x));
    }
    return hash;
}

using std::cin;
using std::cout;

int main() {
    cin.tie(nullptr)->sync_with_stdio(false); // 加速IO
    int m;                                    // 树的数量
    cin >> m;
    // 处理每棵树
    for (int t = 1; t <= m; t++) {
        cin >> n; // 当前树的节点数
        // 构建树结构（输入格式：每个节点的父节点）
        for (int i = 1; i <= n; i++) {
            int fa;
            cin >> fa;
            if (fa) { // 如果有父节点
                edge[fa].push_back(i);
                edge[i].push_back(fa);
            }
        }
        // 寻找重心
        getCentroid(1, 0);
        Hash2 hash; // 存储树的哈希对
        // 计算第一个重心为根的哈希值
        hash.first = getHash(centroid[0], 0);
        // 如果有第二个重心
        if (centroid[1]) {
            hash.second = getHash(centroid[1], 0);
            // 保持哈希对有序，便于比较
            if (hash.first > hash.second) {
                std::swap(hash.first, hash.second);
            }
        } else {
            // 如果只有一个重心，两个值相同
            hash.second = hash.first;
        }
        // 如果这是新的哈希值，记录树编号
        if (!trees.count(hash)) {
            trees[hash] = t;
        }
        // 输出该树对应的第一个同构树的编号
        cout << trees[hash] << '\n';
        // 清空数据，准备处理下一棵树
        for (int i = 1; i <= n; i++) {
            edge[i].clear();
        }
        centroid[0] = centroid[1] = 0;
    }
}