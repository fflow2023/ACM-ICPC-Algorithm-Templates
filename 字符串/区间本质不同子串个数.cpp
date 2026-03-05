/* 后缀自动机+LCT维护，用于高效处理字符串子串出现次数查询，时间复杂度O(nlogn) */
#include <bits/stdc++.h>
using namespace std;
const int maxn = 210000; //maxn应当大于最大字符串长度的2倍

// 后缀自动机节点
int par[maxn], len[maxn], go[maxn][26]; // 父节点、最大长度、转移边

// LCT节点
int ch[maxn][2], fa[maxn], stk[maxn], pos[maxn]; // 左右孩子、父节点、栈、位置标记
int cur, root, last; // 节点计数器、根节点、最后节点

// 线段树结构（维护等差数列区间加）
struct stnode {
	int l, r;
	int lc, rc;
	long long a, d; // 首项和公差
};
struct segment {
	stnode tree[maxn * 4];
	int tc;
	int root;
	
	// 初始化线段树
	int init_tree(int l, int r) {
		int mid = (l + r) / 2;
		int pos = ++tc;
		tree[pos].l = l;
		tree[pos].r = r;
		tree[pos].a = tree[pos].d = 0;
		if (l != r) {
			tree[pos].lc = init_tree(l, mid);
			tree[pos].rc = init_tree(mid + 1, r);
		}
		return pos;
	}
	
	// 单点查询
	long long query_tree(int pos, int p) {
		int mid = (tree[pos].l + tree[pos].r) / 2;
		if (tree[pos].l == tree[pos].r) {
			return tree[pos].a;
		}
		else {
			if (p <= mid) {
				return query_tree(tree[pos].lc, p) + tree[pos].a + (p - tree[pos].l) * tree[pos].d;
			}
			else {
				return query_tree(tree[pos].rc, p) + tree[pos].a + (p - tree[pos].l) * tree[pos].d;
			}
		}
	}
	
	// 区间更新（等差数列）
	void update_tree(int pos, int l, int r, long long a, long long d) {
		int mid = (tree[pos].l + tree[pos].r) / 2;
		if (tree[pos].l == l and r == tree[pos].r) {
			tree[pos].a += a;
			tree[pos].d += d;
		}
		else {
			if (r <= mid) {
				update_tree(tree[pos].lc, l, r, a, d);
			}
			else if (l <= mid) {
				update_tree(tree[pos].lc, l, mid, a, d);
				update_tree(tree[pos].rc, mid + 1, r, a + (mid + 1 - l) * d, d);
			}
			else {
				update_tree(tree[pos].rc, l, r, a, d);
			}
		}
	}
	
	// 封装查询
	long long query(int p) {
		return query_tree(root, p + 1); // 转换为1-based
	}
	
	// 封装更新
	void update(int l, int r, long long a, long long d) {
		if (l <= r)
			update_tree(root, l + 1, r + 1, a, d); // 转换为1-based
	}
	
	// 初始化
	void init(int x) {
		tc = 0;
		root = init_tree(1, x);
	}
} tree;

// 处理区间更新
void solve(int L, int R, int x, int index) {
	if (x == -1) { // 无前驱位置
		tree.update(index - R + 1, index - L + 1, R - L + 1, -1); // 等差数列更新
	}
	else {
		int length = min(R - L + 1, index - x); // 重叠长度
		// 分三段更新
		tree.update(x - R + 2, x - R + length, 1, 1);
		tree.update(index - L - length + 3, index - L + 1, length - 1, -1);
		tree.update(x - R + length + 1, index - L - length + 2, length, 0);
	}
}

// LCT辅助函数
inline bool son(int x) {
	return ch[fa[x]][1] == x;
}
inline bool isroot(int x) {
	return ch[fa[x]][1] != x && ch[fa[x]][0] != x;
}
inline void pushdown(int x) {
	pos[ch[x][0]] = pos[ch[x][1]] = pos[x]; // 下传位置标记
}

// LCT旋转操作
void rotate(int x) {
	int y = fa[x], z = fa[y], c = son(x);
	if (!isroot(y))
		ch[z][son(y)] = x;
	fa[x] = z;
	ch[y][c] = ch[x][!c];
	fa[ch[y][c]] = y;
	ch[x][!c] = y;
	fa[y] = x;
}

// LCT伸展操作
void splay(int x) {
	int top = 0;
	stk[++top] = x;
	for (int i = x; !isroot(i); i = fa[i])
		stk[++top] = fa[i];
	while (top)
		pushdown(stk[top--]); // 下传标记
	for (int y = fa[x]; !isroot(x); rotate(x), y = fa[x]) if (!isroot(y))
		son(x) ^ son(y) ? rotate(x) : rotate(y);
}

// LCT访问操作
void access(int nd, int index) {
	for (int y = nd, x = fa[nd]; y > 1; y = x, x = fa[x]) {
		if (x) {
			splay(x);
			ch[x][1] = y;
		}
		solve(len[x] + 1, len[y], pos[y], index); // 处理路径上的更新
	}
}

// LCT断开操作
void cut(int x) {
	splay(x);
	fa[ch[x][0]] = fa[x];
	fa[x] = ch[x][0] = 0;
}

// 后缀自动机创建新状态
int newstate(int length) {
	len[cur] = length;
	return cur++;
}

// 初始化
void init() {
	memset(par, 0, sizeof(par));
	memset(ch, 0, sizeof(ch));
	memset(fa, 0, sizeof(fa));
	memset(go, 0, sizeof(go));
	memset(pos, -1, sizeof(pos));
	cur = 1;
	root = last = newstate(0);
}

// 后缀自动机扩展
void extend(int w, int index) {
	int x = last;
	int nx = newstate(len[x] + 1);
	while (x && !go[x][w])
		go[x][w] = nx, x = par[x];
	if (!x)
		par[nx] = root, fa[nx] = root;
	else {
		int y = go[x][w];
		if (len[x] + 1 == len[y])
			par[nx] = y, fa[nx] = y;
		else {
			int ny = newstate(len[x] + 1);
			memcpy(go[ny], go[y], sizeof(go[y]));
			fa[ny] = par[y], par[ny] = par[y];
			cut(y);
			pos[ny] = pos[y];
			fa[y] = ny, par[y] = ny;
			fa[nx] = ny, par[nx] = ny;
			while (x && go[x][w] == y)
				go[x][w] = ny, x = par[x];
		}
	}
	last = nx;
	access(last, index);
	splay(last);
	pos[last] = index;
}

char s[maxn];
vector<pair<int, int>> Q[maxn]; // 查询存储 多组数据时要清空
long long answer[maxn];

int main() {
	//freopen("in.txt", "r", stdin);
	scanf("%s", s);
	int n = strlen(s);
	init();
	tree.init(n + 10);
	
	int m;
	scanf("%d", &m);
	for (int i = 0; i < m; ++i) {
		int L, R;
		scanf("%d %d", &L, &R);
		--L; --R;
		Q[R].emplace_back(L, i); // 按右端点存储查询
	}
	
	for (int i = 0; i < n; ++i) {
		extend(s[i] - 'a', i); // 逐个字符扩展自动机
		for (auto [L, id] : Q[i])
			answer[id] = tree.query(L); // 处理查询
	}
	
	for (int i = 0; i < m; ++i)
		printf("%lld\n", answer[i]);
	return 0;
}