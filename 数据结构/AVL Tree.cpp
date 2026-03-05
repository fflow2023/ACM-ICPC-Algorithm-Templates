#include <bits/stdc++.h>
using namespace std;
/* 
 * 本代码实现了一个AVL树（自平衡二叉搜索树）的插入操作。
 * 主要功能：维护有序数据集，在插入元素后自动通过旋转操作保持树的平衡。
 * 时间复杂度：所有插入操作的时间复杂度为 O(log n)，其中 n 为树中节点数量。
 *            每次插入最多需要两次旋转操作以维持AVL树的平衡条件。
 */

struct node {
	node *ch[2];  // 左右子节点指针数组，ch[0]左子树，ch[1]右子树
	int height, value; // 节点高度和存储的数值
	node() : height(0), value(0), ch() {} // 构造函数初始化
	void maintain() {  // 更新节点高度
		height = max(ch[0]->height, ch[1]->height) + 1;
	}
}*nil = new node; // 全局空节点（哨兵节点）

// 旋转操作：d=0表示右旋，d=1表示左旋
void rotate(node* &o, int d) {
	node* k = o->ch[d ^ 1]; // 获取旋转轴节点（d^1: 0->1, 1->0）
	o->ch[d ^ 1] = k->ch[d]; // 轴节点的子节点挂载到原根节点
	k->ch[d] = o; // 原根节点成为轴节点的子节点
	o->maintain(); k->maintain(); // 更新旋转后节点的高度
	o = k; // 更新根节点指针为旋转后的新根
}

// AVL树插入函数：递归插入并维护平衡
node *Insert(int X, node *T)
{
	if (T == nil) { // 到达空节点位置，创建新节点
		T = new node;
		T->value = X;
		T->height = 0;
		T->ch[0] = T->ch[1] = nil;
	}
	else if (X < T->value) { // 向左子树递归插入
		T->ch[0] = Insert(X, T->ch[0]);
		// 检查左子树高度是否比右子树高2（失衡）
		if (T->ch[0]->height - T->ch[1]->height == 2) {
			// 检查是否为LR型失衡（新节点在左子树的右侧）
			if (X >= T->ch[0]->value)
				rotate(T->ch[0], 0); // 先左旋左子树（调整为LL型）
			rotate(T, 1); // 右旋当前节点（平衡LL型）
		}
	}
	else if (X > T->value) { // 向右子树递归插入
		T->ch[1] = Insert(X, T->ch[1]);
		// 检查右子树高度是否比左子树高2（失衡）
		if (T->ch[1]->height - T->ch[0]->height == 2){
			// 检查是否为RL型失衡（新节点在右子树的左侧）
			if (X <= T->ch[1]->value)
				rotate(T->ch[1], 1); // 先右旋右子树（调整为RR型）
			rotate(T, 0); // 左旋当前节点（平衡RR型）
		}
	}
	T->height = max(T->ch[0]->height, T->ch[1]->height) + 1; // 更新当前节点高度
	return T;
}

int main() {
	//	freopen("in.txt", "r", stdin);
	int n;
	scanf("%d", &n);
	node *root = nil; // 初始化空树
	for (int i = 0; i < n; ++i) {
		int val;
		scanf("%d", &val);
		root = Insert(val, root); // 插入新值并更新根节点
	}
	printf("%d\n", root->value); // 输出根节点值（不一定是插入值，因旋转会改变根）
	return 0;
}