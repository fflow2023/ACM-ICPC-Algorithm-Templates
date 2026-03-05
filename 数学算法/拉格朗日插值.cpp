/*拉格朗日插值法 O(N^2)
f(x) = \sum_{i=0}^{n-1} y_i \prod_{j \neq i} \frac{x - x_j}{x_i - x_j}
通过预处理分母 \prod_{j \neq i}(x_i - x_j) 和分子多项式
M(x)=\prod_{i}(x-x_i)，高效计算各基函数。
*/
#include <bits/stdc++.h>
constexpr int MOD = 998244353; // 定义模数，用于所有计算
using LL = long long;          // 使用长整型防止乘法溢出

// 计算整数k在模MOD下的乘法逆元（费马小定理）
int inv(int k) {
    int res = 1;
    // 快速幂：计算k^(MOD-2) mod MOD
    for (int e = MOD - 2; e; e /= 2) {
        if (e & 1)
            res = (LL)res * k % MOD; // 若当前二进制位为1，累乘当前k
        k = (LL)k * k % MOD;         // 平方k
    }
    return res;
}

// 拉格朗日插值：通过点集(x_i, y_i)构造n-1次多项式
std::vector<int> lagrange_interpolation(const std::vector<int> &x, const std::vector<int> &y) {
    const int n = x.size();
    // M(x) = ∏_{i=0}^{n-1}(x - x_i)，n次多项式，系数从低到高存储
    std::vector<int> M(n + 1, 0);
    // px[i] = ∏_{j≠i}(x_i - x_j)，即拉格朗日基函数的分母
    std::vector<int> px(n, 1);
    // 结果多项式f(x)的系数（常数项在前，最高次项在后）
    std::vector<int> f(n, 0);

    // 步骤1：构造多项式M(x)（动态规划）
    M[0] = 1; // 初始化：常数项为1
    for (int i = 0; i < n; ++i) {
        // 每次乘以(x - x_i)：倒序更新避免覆盖
        for (int j = i; j >= 0; --j) {
            // M[j+1] += M[j]（系数升幂）
            M[j + 1] = (M[j] + M[j + 1]) % MOD;
            // M[j] *= (-x_i)（当前项乘-xi）
            M[j] = (LL)M[j] * (MOD - x[i]) % MOD;
        }
    }

    // 步骤2：计算每个插值点的分母px[i]
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            if (i != j) {
                // 累乘(x_i - x_j)，注意取模处理负数
                px[i] = (LL)px[i] * (x[i] - x[j] + MOD) % MOD;
            }
        }
    }

    // 步骤3：组合拉格朗日多项式f(x)
    for (int i = 0; i < n; ++i) {
        // 计算当前项的系数：y_i / px_i
        LL t = (LL)y[i] * inv(px[i]) % MOD;
        // 多项式除法：计算M(x)/(x-x_i)的系数
        LL k = M[n]; // 从最高次项开始（n次项）
        // 递推求商多项式系数（从高次到低次）
        for (int j = n - 1; j >= 0; --j) {
            // 累加当前插值基函数的贡献：t * [M(x)/(x-x_i)]
            f[j] = (f[j] + k * t) % MOD;
            // 递推关系：k = M[j] + k * x_i
            k = (M[j] + k * x[i]) % MOD;
        }
    }
    return f;
}

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int n, k;
    std::cin >> n >> k; // 输入点数和待求点
    std::vector<int> x(n), y(n);
    for (int i = 0; i < n; ++i)
        std::cin >> x[i] >> y[i]; // 输入每个点坐标

    // 获取插值多项式系数
    const auto f = lagrange_interpolation(x, y);
    int v = 0;
    // 霍纳法则计算多项式在x=k处的值
    for (int i = n - 1; i >= 0; --i)
        v = ((LL)v * k + f[i]) % MOD; // 从最高次项开始迭代

    std::cout << v << '\n';
    return 0;
}