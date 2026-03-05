#include <bits/stdc++.h>
#define MAXN 1000000
using namespace std;
bool check(int x){};
int bsearch_Upper(int left, int right){//求满足ok函数的值的上界（满足ok函数的最大值）
	while (left <= right) {
			int mid = (left + right)/ 2;
			if (check(mid)) left = mid + 1;
			else right = mid - 1;
		}
	return right;
}
int bsearch_Lower(int left, int right){//求满足ok函数的值的下界（满足ok函数的最小值）
	while (left <= right) {
			int mid = (left + right)/ 2;
			if (check(mid)) right = mid - 1;
			else left = mid + 1;
		}
	return left;
}
/*
C++ 标准库中实现了查找首个不小于给定值的元素的函数std::lower_bound 和查找首个大于给定值的元素的函数std::upper_bound，二者均定义于头文件 <algorithm> 中。
二者均采用二分实现，所以调用前必须保证元素有序。
// 升序数组中：
upper_bound(a.begin(), a.end(), x); // 查找第一个 > x的元素
lower_bound(a.begin(), a.end(), x); // 查找第一个 >= x的元素
// 降序数组中：
upper_bound(a.begin(), a.end(), x, greater<type>()); // 查找第一个 < x的元素
lower_bound(a.begin(), a.end(), x, greater<type>()); // 查找第一个 <= x的元素
函数前两个参数分别是已被排序的序列的起始迭代器位置和结束迭代器位置， 将要被查询的范围为[ first, last )，是一个左闭右开区间的范围。 第三个参数则是需要搜寻的元素的值。最后返回查询成功的迭代器的地址。 搜索的序列当中若无合法答案返回 last 迭代器地址
*/