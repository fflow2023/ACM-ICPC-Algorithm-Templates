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