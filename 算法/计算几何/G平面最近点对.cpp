/*
给定平面上n个点，求最近点对之间的距离。
分治算法 + 归并排序O(nlogn)*/
// Need: dist()
Point p[N], t[N];	// p[] 存点, t[] 是辅助数组

double divide(int l, int r) {
    double d = 2e9;
    if (l == r) return d;
    int mid = l + r >> 1;
    Point tmp = p[mid];
    d = min(divide(l, mid), divide(mid + 1, r));	// 分治

    // 归并排序部分
    int k = 0, i = l, j = mid + 1, tt = 0;
    while (i <= mid && j <= r)
        if (p[i].y < p[j].y) t[k++] = p[i++];
        else t[k++] = p[j++];
    while (i <= mid) t[k++] = p[i++];
    while (j <= r) t[k++] = p[j++];
    for (i = l, j = 0; i <= r; i++, j++) p[i] = t[j];

    for (int i = 0; i < k; i++)
        if (fabs(tmp.x - t[i].x) < d) t[tt++] = t[i];
    
    for (int i = 0; i < tt; i++)
        for (int j = i + 1; j < tt && t[j].y - t[i].y < d; j++)
            d = min(d, dist(t[i], t[j]));
    return d;
}

// 调用
int n;	// 点的个数
double dis = divide(1, n);
