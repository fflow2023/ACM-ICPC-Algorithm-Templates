// 并查集、按秩合并
int fa[MAXN], Rank[MAXN];
inline void init(int n) {
    for (int i = 1; i <= n; ++i) {
        fa[i] = i;
        Rank[i] = 1;
    }
}
int find(int x) {
    return x == fa[x] ? x : (fa[x] = find(fa[x]));
}
inline void merge(int i, int j) {
    int x = find(i), y = find(j);
    if (Rank[x] <= Rank[y])
        fa[x] = y;
    else
        fa[y] = x;
    if (Rank[x] == Rank[y] && x != y)
        Rank[y]++;
}