/*
给定平面上的点集，凸包就是将最外层的点连接起来构成的凸多边形，它能包含点集中的所有点。
Andrew算法：O(nlogn)
*/

// Need: (<), Cross()

Point s[N];	// 用来存凸包多边形的顶点
int top = 0;

// 点集 p[] 的下标从 1 开始, 长度为 n
void Andrew(Point *p, int n) {
    sort(p + 1, p + n + 1);
    for (int i = 1; i <= n; i++) {  // 下凸包
        while (top > 1 && Cross(s[top - 1], s[top], p[i]) <= 0) top--;
        s[++top] = p[i];
    }
    int t = top;
    for (int i = n - 1; i >= 1; i--) {	// 上凸包
        while (top > t && Cross(s[top - 1], s[top], p[i]) <= 0) top--;
        s[++top] = p[i];
    }

    top--;  // 因为首尾都会加一次第一个点, 所以去掉最后一个
}
