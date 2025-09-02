// Need: (-, ^), len(), sgn()

// 排序常数大, 但精度高

Point p[N];	// 要排序的点
Point o(0, 0);	// 极点自定义

// 获取象限 (0, 1, 2, 3)
int Quadrant(Vector p) { return sgn(p.y < 0) << 1 | sgn(p.x < 0) ^ sgn(p.y < 0); }

// 比较函数
bool cmp(Point a, Point b) {
    Vector p = a - o, q = b - o;
    int x = Quadrant(p), y = Quadrant(q);
    if (x == y) {
        if (sgn(p ^ q) == 0) return len(p) < len(q);
        return sgn(p ^ q) > 0;
    }
    return x < y;
}
