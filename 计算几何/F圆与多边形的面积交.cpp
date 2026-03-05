/*给定一个多边形和圆，求多边形和圆的面积交。
三角剖分 O(nT) */
// Need: (-, +, *D, *, ^, /), sgn(), Intersection_line(点向量版), OnSegment(), Rotate()
// SectorArea(), Angle(), norm(), len(), dist(), 

// 返回圆点到 ab 线段的距离, 并带回圆与线段的交点 pa, pb
double getDP2(Point a, Point b, Circle c, Point &pa, Point &pb) {
    Point o = c.o;
    double R = c.r;
    Point e = Intersection_line(a, b - a, o, Rotate(b - a, PI / 2));	// 垂足点
    double d = dist(o, e);
    if (!OnSegment(e, a, b)) d = min(dist(o, a), dist(o, b));
    if (R <= d) return d;
    double Len = sqrt(R * R - dist(o, e) * dist(o, e));
    pa = e + norm(a - b) * Len;
    pb = e + norm(b - a) * Len;
    return d;
}

double getArea(Point a, Point b, Circle C) {	// 面积的交
    Point o = C.o;
    double R = C.r;
    if (sgn(a ^ b) == 0) return 0;	// 共线
    double da = dist(o, a), db = dist(o, b);
    if (sgn(R - da) >= 0 && sgn(R - db) >= 0) return (a ^ b) / 2;	// ab 在圆内
    Point pa, pb;
    double d = getDP2(a, b, C, pa, pb);
    if (sgn(R - d) <= 0) return SectorArea(a, b, R);	// ab 在圆外
    if (sgn(R - da) >= 0) return (a ^ pb) / 2 + SectorArea(pb, b, R);	// a 在圆内
    if (sgn(R - db) >= 0) return SectorArea(a, pa, R) + (pa ^ b) / 2;	// b 在圆内
    return SectorArea(a, pa, R) + (pa ^ pb) / 2 + SectorArea(pb, b, R);	// ab 是割线
}

// 返回所求的面积交
double Intersection_Area(Point *p, int n, Circle C) {
    // 平移
    for (int i = 0; i < n; i++) p[i] = p[i] - C.o;
    C.o = Point(0.0, 0.0);

    double area = 0;
    for (int i = 0, j = n - 1; i < n; j = i++) area += getArea(p[j], p[i], C);
    return fabs(area);
}

// 调用
Point p[N];
int n;
Circle C;

double area = Intersection_Area(p, n, C);
