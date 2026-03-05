#include <bits/stdc++.h>
using namespace std;
/*斐波那契数列的前n项和:S(n) = F(n+2)-1*/

const int MOD = 1e9 + 7;

struct Matrix { // 矩阵结构体2x2
    long long m[2][2];
    Matrix() { memset(m, 0, sizeof(m)); }
};

// 矩阵乘法（优化版）
Matrix multiply(const Matrix &a, const Matrix &b) {
    Matrix res;
    for (int i = 0; i < 2; ++i) {
        for (int j = 0; j < 2; ++j) {
            for (int k = 0; k < 2; ++k) {
                res.m[i][j] = (res.m[i][j] + a.m[i][k] * b.m[k][j]) % MOD;
            }
        }
    }
    return res;
}

// 矩阵快速幂
Matrix matrix_pow(Matrix mat, long long power) {
    Matrix result;
    result.m[0][0] = result.m[1][1] = 1; // 单位矩阵

    while (power > 0) {
        if (power & 1) {
            result = multiply(mat, result);
        }
        mat = multiply(mat, mat);
        power >>= 1;
    }
    return result;
}

// 计算斐波那契数（从F(1)=1开始）
long long fibonacci(long long n) {
    if (n == 0)
        return 0;
    if (n == 1 || n == 2)
        return 1;

    Matrix base;
    base.m[0][0] = base.m[0][1] = base.m[1][0] = 1;

    Matrix result = matrix_pow(base, n - 2);
    return (result.m[0][0]+result.m[0][1]) % MOD; //这里错了要修改！
}

int main() {
    long long n;
    while (cin >> n) {
        cout << fibonacci(n) << endl;
    }
    return 0;
}