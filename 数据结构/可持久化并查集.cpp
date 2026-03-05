/* 可持久化并查集，支持合并、查询连通性和版本回退。使用动态开点线段树维护父节点和集合大小，时间复杂度O(mlogn) */
#include <bits/stdc++.h>
using namespace std;
const int maxn = 210000;
struct node {
	int lc, rc, fa, size;  // 左右子节点指针、父节点、集合大小
} t[maxn * 40]; //若内存不够，可以考虑改成按深度合并
int cur, length;  // 当前节点计数器和元素总数

void init(int n) {
	cur = 0;
	length = n;
}

// 递归构建初始线段树（每个叶子节点独立成集合）
int build(int L = 1, int R = length) {
	int p = ++cur;
	t[p].fa = L;  // 初始父节点指向自己
	t[p].size = 1;  // 初始集合大小为1
	if (L < R) {
		int mid = (L + R) >> 1;
		t[p].lc = build(L, mid);    // 递归构建左子树
		t[p].rc = build(mid + 1, R); // 递归构建右子树
	}
	return p;
}

// 在指定版本基础上修改某个位置的父节点（路径复制）
int link(int i, int pos, int fa, int L = 1, int R = length) {
	int p = ++cur; t[p] = t[i];  // 复制原节点
	t[p].fa = fa;  // 更新父节点值
	if (L < R) {
		int mid = (L + R) >> 1;
		if (pos <= mid)
			t[p].lc = link(t[p].lc, pos, fa, L, mid);  // 递归修改左子树
		else
			t[p].rc = link(t[p].rc, pos, fa, mid + 1, R); // 递归修改右子树
	}
	return p;
}

// 更新指定位置的集合大小（路径复制）
int update(int i, int pos, int size, int L = 1, int R = length) {
	int p = ++cur; t[p] = t[i];  // 复制原节点
	if (L == R)
		t[p].size += size;  // 叶子节点更新集合大小
	else {
		int mid = (L + R) >> 1;
		if (pos <= mid)
			t[p].lc = update(t[p].lc, pos, size, L, mid);  // 递归更新左子树
		else
			t[p].rc = update(t[p].rc, pos, size, mid + 1, R); // 递归更新右子树
	}
	return p;
}

// 查询指定位置的节点编号
int query(int p, int pos, int L = 1, int R = length) {
	if (L == R)
		return p;  // 返回叶子节点编号
	else {
		int mid = (L + R) >> 1;
		if (pos <= mid)
			return query(t[p].lc, pos, L, mid);  // 递归查询左子树
		else
			return query(t[p].rc, pos, mid + 1, R); // 递归查询右子树
	}
}

// 带路径压缩的查找（实际未压缩，仅递归查找）
int find(int i, int pos) {
	int p = query(i, pos);  // 获取位置对应节点
	return t[p].fa == pos ? p : find(i, t[p].fa);  // 递归查找根节点
}

// 合并两个集合（按大小合并）
int join(int i, int x, int y) {
	int a = find(i, x);  // 查找x的根节点
	int b = find(i, y);  // 查找y的根节点
	if (t[a].fa != t[b].fa) {  // 不在同一集合时合并
		if (t[a].size > t[b].size)  // 保证a是小集合
			swap(a, b);
		int p = link(i, t[a].fa, t[b].fa);  // 将a的父节点指向b
		p = update(p, t[b].fa, t[a].size);  // 更新b的集合大小
		return p;
	}
	return i;  // 已在同一集合则直接返回
}

// 判断两个元素是否连通
bool same(int i, int x, int y) {
	int a = find(i, x);  // 查找x的根
	int b = find(i, y);  // 查找y的根
	return t[a].fa == t[b].fa;  // 比较根节点是否相同
}

int main() {
	//freopen("in.txt", "r", stdin);
	static int root[maxn];  // 存储各版本根节点
	int n, m;
	scanf("%d %d", &n, &m);
	init(n);
	int r = root[0] = build();  // 初始化版本0
	for (int i = 1; i <= m; ++i) {
		int tp, x, y, k;
		scanf("%d", &tp);
		if (tp == 1) {  // 合并操作
			scanf("%d %d", &x, &y);
			r = join(r, x, y);  // 更新当前版本
		}
		else if (tp == 2) {  // 回退版本
			scanf("%d", &k);
			r = root[k];  // 切换到历史版本
		}
		else {  // 查询连通性
			scanf("%d %d", &x, &y);
			int ans = same(r, x, y);
			printf("%d\n", ans);
		}
		root[i] = r;  // 存储当前版本
	}
	return 0;
}