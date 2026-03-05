// 树哈希、 统计一棵有根树所有不同构的子树数量
#include <bits/stdc++.h>
using ull = unsigned long long; // 定义无符号长整型别名

// 生成一个随机掩码，用于哈希计算，增加随机性防止被卡
const ull mask = std::mt19937_64(time(nullptr))();
// 哈希移位函数：通过异或和位移操作生成随机性强的哈希值
ull shift(ull x) {
    x ^= mask;    // 先与掩码异或
    x ^= x << 13; // 左移13位后异或
    x ^= x >> 7;  // 右移7位后异或
    x ^= x << 17; // 左移17位后异或
    x ^= mask;    // 再次与掩码异或
    return x;
}
constexpr int N = 1e6 + 10; // 定义最大节点数
int n;                      // 节点数量
ull hash[N];                // 存储每个节点的哈希值
std::vector<int> edge[N];   // 邻接表存储树结构
std::set<ull> trees;        // 用于存储所有不同的子树哈希值
// DFS计算每个节点的哈希值
void getHash(int x, int p) { // x:当前节点, p:父节点
    hash[x] = 1;             // 叶子节点的基础哈希值
    // 遍历所有子节点
    for (int i : edge[x]) {
        if (i == p) { // 跳过父节点
            continue;
        }
        getHash(i, x);             // 递归计算子节点的哈希值
        hash[x] += shift(hash[i]); // 将子节点的哈希值移位后累加到当前节点
    }

    trees.insert(hash[x]); // 将当前节点的哈希值加入集合（自动去重）
}
using std::cin;
using std::cout;
int main() {
    cin.tie(nullptr)->sync_with_stdio(false); // 加速输入输出
    cin >> n;                                 // 读取节点数
    // 构建树的邻接表
    for (int i = 1; i < n; i++) {
        int u, v;
        cin >> u >> v;
        edge[u].push_back(v);
        edge[v].push_back(u);
    }
    getHash(1, 0); // 从节点1开始计算哈希值（以1为根）
    // 输出不同子树哈希值的数量，即不同构的子树个数
    cout << trees.size();
}