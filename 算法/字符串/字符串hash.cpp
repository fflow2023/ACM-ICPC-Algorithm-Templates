/* 字符串哈希预处理，支持快速查询子串哈希值，时间复杂度O(n)预处理+O(1)查询 */
#include <bits/stdc++.h>
using namespace std;
const int maxn = 210000;
const unsigned long long x = 123; // 哈希基数
unsigned long long H[maxn], xp[maxn]; // 哈希数组和基数幂次数组
char s[maxn];
int n;

// 初始化哈希数组和幂次数组
void init()
{
	n = strlen(s);
	H[n] = 0; // 末尾哨兵
	// 倒序计算哈希值（方便计算任意起点的子串）
	for (int i = n - 1; i >= 0; --i)
		H[i] = H[i + 1] * x + s[i] - 'a' + 1; // 字符映射到1-26
	// 预处理x的幂次
	xp[0] = 1;
	for (int i = 1; i <= n; ++i)
		xp[i] = xp[i - 1] * x;
}

// 计算从i开始长度为L的子串哈希值
unsigned long long Hash(int i, int L)
{
	return H[i] - H[i + L] * xp[L]; // 哈希差值计算
}

int main()
{
	strcpy(s, "abcdabcfg"); // 测试字符串
	init();
	// 测试用例
	cout << Hash(0, 3) << endl; // "abc"的哈希
	cout << Hash(4, 3) << endl; // "abc"的哈希（相同子串应得到相同哈希）
	cout << Hash(1, 3) << endl; // "bcd"的哈希
	return 0;
}