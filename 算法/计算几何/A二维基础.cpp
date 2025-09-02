#include <bits/stdc++.h>
using namespace std;
const double eps = 1e-8;	// 根据题目精度要求进行修改
const double PI = acos(-1.0);	// pai, 3.1415926....

int sgn(double x) {	// 进行判断, 提高精度
    if (fabs(x) < eps) return 0;	// x == 0, 精度范围内的近似相等
    return x > 0 ? 1 : -1;			// 返回正负
}

int sgn(double x) { return x < -eps ? -1 : x > eps; }

// 点+向量 Need: sgn()
typedef struct Point {
    double x, y;
    Point(double x = 0, double y = 0) : x(x), y(y) {}  // 构造函数, 初始值为 0
    // 重载运算符
    // 点 - 点 = 向量(向量AB = B - A)
    Point operator- (const Point &B) const { return Point(x - B.x, y - B.y); }
    // 点 + 点 = 点, 点 + 向量 = 向量, 向量 + 向量 = 向量
    Point operator+ (const Point &B) const { return Point(x + B.x, y + B.y); }
    // 向量 × 向量 (叉积)
    double operator^ (const Point &B) const { return x * B.y - y * B.x; }
    // 向量 · 向量 (点积)
    double operator* (const Point &B) const { return x * B.x + y * B.y; }
    // 点 * 数 = 点, 向量 * 数 = 向量
    Point operator* (const double &B) const { return Point(x * B, y * B); }
    // 点 / 数 = 点, 向量 / 数 = 向量
    Point operator/ (const double &B) const { return Point(x / B, y / B); }
    // 判断大小, 一般用于排序
    bool operator< (const Point &B) const { return x < B.x || (x == B.x && y < B.y); }
    // 判断相等, 点 == 点, 向量 == 向量, 一般用于判断和去重
    bool operator== (const Point &B) const { return sgn(x - B.x) == 0 && sgn(y - B.y) == 0; }
    // 判断不相等, 点 != 点, 向量 != 向量
    bool operator!= (const Point &B) const { return sgn(x - B.x) || sgn(y - B.y); }
} Vector;

// 两点间距离（Dist）Need: (-, *)
double dist(Point a, Point b) { return sqrt((a - b) * (a - b)); }

// 向量的模（Len） Need: (*)
double len(Vector A) { return sqrt(A * A); }

// 单位向量（Norm） Need: (/), len()
Vector norm(Vector A) { return A / len(A); }

// 两向量的夹角（Angle） Need: (*), len(), PI
double Angle(Vector A, Vector B) {
    double t = acos((A * B) / len(A) / len(B));
    return t;               // 返回 [0, π]
    return t * (180 / PI);  // 返回 [0, 180] (角度)
}

// 判断点在直线（向量）的哪边（Cross） Need: (-, ^), sgn()
// 点在直线上, 返回 0 (三点共线)
// 点在直线的逆时针方向, 返回 1
// 点在直线的顺时针方向, 返回 -1
// 点 a, b (向量ab) 所在的直线和点 c
// 使用的时候要注意 a 和 b 的顺序, 有时顺序不同, 结果不同
int Cross(Point a, Point b, Point c) { return sgn((b - a) ^ (c - a)); }

// 逆转角（Rotate） Need: (*, ^)
// 向量 A 和要逆时针转的角度 [0, PI]
// PI / 2, 90度
Vector Rotate(Vector A, double b) {
    Vector B(sin(b), cos(b));
    return Vector(A ^ B, A * B);
}

// 直线
struct Line {
    Point s, e;
    Line() {}
    Line(Point x, Point y):s(x), e(y) {}
};

// 判断三点共线 Need: sgn(), 操作符重载(-, ^)
bool In_one_line(Point A, Point B, Point C) { return !sgn((B - A) ^ (C - B)); }

//点到直线的距离（Dist_point_to_line) 点 P 到直线 AB 的距离 Need: (-, ^), len()
double Dist_point_to_line(Point P, Point A, Point B) {
    Vector v1 = B - A, v2 = P - A;
    return fabs((v1 ^ v2) / len(v1));
}

// 点到线段的距离（Dist_point_to_seg） Need: 操作符重载(==, -, *, ^), len(), sgn()
double Dist_point_to_seg(Point P, Point A, Point B) {
    if (A == B) return len(P - A);		// 如果重合, 那么就是两点的距离
    Vector v1 = B - A, v2 = P - A, v3 = P - B;
    if (sgn(v1 * v2) < 0) return len(v2);	// AP 最短
    if (sgn(v1 * v3) > 0) return len(v3);	// BP 最短
    return fabs((v1 ^ v2) / len(v1));		// 垂线
}

// 判断点是否在线段上（OnSegment）Need: (-, *, ^), sgn()
bool OnSegment(Point P, Point A, Point B) {
    Vector PA = A - P, PB = B - P;
    return sgn(PA ^ PB) == 0 && sgn(PA * PB) <= 0;	// <=, 包括端点; <, 不包括端点
}
// 判断直线与线段是否相交（Intersect_line_seg） Need: Cross()
// 直线 ab 与线段 cd 相交返回 true 不相交返回 false
bool Intersect_line_seg(Point a, Point b, Point c, Point d) {
    return Cross(a, b, c) * Cross(a, b, d) <= 0;
}

// 判断两线段是否相交（Intersect_seg） Need: Cross(), OnSegment()
// 线段 ab 与线段 cd相交, 返回 true (包括端点相交) 不相交, 返回 false
bool Intersect_seg(Point a, Point b, Point c, Point d) {
    if (OnSegment(a, c, d) || OnSegment(b, c, d) || OnSegment(c, a, b) || OnSegment(d, a, b)) return 1;
    if (Cross(a, b, c) * Cross(a, b, d) >= 0) return 0;
    if (Cross(c, d, a) * Cross(c, d, b) >= 0) return 0;
    return 1;
}

// 判断两直线平行（Line_parallel)Need: (-, ^), sgn()
// 返回true: 平行/重合, false: 相交
bool Line_parallel(Line A, Line B) { return sgn((A.s - A.e) ^ (B.s - B.e)) == 0; }

//求两直线交点 Need: (-, *D, ^)
// 首先要判断两直线是否相交, 即不平行(不重合)
// a, b 所在直线与 c, d 所在直线的交点
Point Intersection_line(Point a, Point b, Point c, Point d) { //两点式
    Vector u = b - a, v = d - c;
    double t = ((a - c) ^ v) / (v ^ u);
    return a + u * t;
}
Point Intersection_line(Point a, Vector u, Point b, Vector v) {//点向式
    double t = ((a - b) ^ v) / (v ^ u);
    return a + u * t;
}

//三角形面积（Triangle_area）海伦公式 Need: 操作符重载(-), len()
double Triangle_area(Point A, Point B, Point C) {
    double a = len(A - B), b = len(A - C), c = len(B - C);
    double p = (a + b + c) / 2;
    return sqrt(p * (p - a) * (p - b) * (p - c));
}
//三角形面积（Triangle_area） Need: (-, ^)
double Triangle_area2(Point A, Point B, Point C) {
    return fabs((B - A) ^ (C - A)) / 2;
}

/*三角形四心
外心：三边中垂线的交点，到三角形三个顶点的距离相同（外接圆圆心）
内心：角平分线的交点，到三角形三边的距离相同（内切圆圆心）
垂心：三条垂线的交点。
重心：三条中线的交点，到三角形三顶点距离的平方和最小的点，三角形内到三边距离之积最大的点。
三角形重心是三点各坐标的平均值 
正余弦定理:
a/sina =b/sinb =c/sinc =2R(外接圆半径)
a^2=b^2+c^2-2bccosA
*/

// 求多边形面积（Polygon_area) Need: (-, ^)
// 因为叉积求得的三角形面积是有向的, 在外面的面积可以正负抵消掉
// 所以能够求任意多边形面积(凸, !凸)
// p[]下标从 0 开始, 长度为 n
double Polygon_area(Point *p, int n) {
    double area = 0;
    for (int i = 1; i <= n - 2; i++) 
        area += (p[i] - p[0]) ^ (p[i + 1] - p[0]);
    return fabs(area / 2);  // 无向面积
	return area / 2;        // 有向面积
}

//鞋带定理（Shoelace formula）// Need: (^)
// 原理和上面相同, 不过是把原点(0, 0) 作为被指向点
// p[] 下标从 0 开始, 长度为 n
double Polygon_area(Point *p, int n) {
    double area = 0;
    for (int i = 0, j = n - 1; i < n; j = i++) 
        area += (p[j] ^ p[i]);
	return fabs(area / 2);  // 无向面积
    return area / 2;        // 有向面积
}

//判断点在多边形内（InPolygon)// Need: sgn(), OnSegment()
// 适用于任意多边形, 不用考虑精度误差和多边形的给出顺序
// 点在多边形边上返回-1, 内返回1, 外返回0
// p[] 的下标从 0 开始, 长度为 n
int InPolygon(Point P, Point *p, int n) {
    bool flag = false;		// 相当于计数
    for (int i = 0, j = n - 1; i < n; j = i++) {
        Point p1 = p[i], p2 = p[j];
        if (OnSegment(P, p1, p2)) return -1;
        if (sgn(P.y - p1.y) > 0 == sgn(P.y - p2.y) > 0) continue;
        if (sgn((P.y - p1.y) * (p1.x - p2.x) / (p1.y - p2.y) + p1.x - P.x) > 0) 
            flag = !flag;
    }
    return flag;
}

//判断凸多边形（Is_convex） Need: (-, ^), sgn()
// 顶点必须按顺时针(或逆时针)给出, 允许共线边
// p[] 下标从 0 开始, 长度为 n
bool Is_contex(Point *p, int n) {
    bool s[3] = {0, 0, 0};
    for (int i = 0, j = n - 1, k = n - 2; i < n; k = j, j = i++) {
        int cnt = sgn((p[i] - p[j]) ^ (p[k] - p[j])) + 1;
        s[cnt] = true;
        if (s[0] && s[2]) return false;
    }
    return true;
}

//圆 Need: Point() 弧长公式：弧长 = 半径 × 圆心角。
struct Circle {
    Point o;
    double r;
    Circle(Point _o = Point(), double _r = 0) : o(_o), r(_r) {}
    
    // 圆的面积
    double Circle_S() { return PI * r * r; }
    // 圆的周长
    double circle_C() { return 2 * PI * r; }
};

// 扇形的面积（SectorArea） Need: (^), Angle(), sgn()
// 扇形的两交点A, B 和圆的半径 R
double SectorArea(Point A, Point B, double R) {
    double angle = Angle(A, B);
    if (sgn(A ^ B) < 0) angle = -angle;
    return R * R * angle / 2;
}

//点与圆的位置关系（Point_with_circle） Need: sgn(), dist()
// 点在圆上, 返回 0
// 点在圆外, 返回 -1
// 点在圆内, 返回 1
int Point_with_circle(Point p, Circle c) {
    double d = dist(p, c.o);
    if (sgn(d - c.r) == 0) return 0;
    if (sgn(d - c.r) > 0) return -1;
    return 1;
}

// 直线与圆的位置关系（Line_with_circle）Need: sgn(), Dist_point_to_line()
// 相切, 返回 0
// 相交, 返回 1
// 相离, 返回 -1
int Line_with_circle(Point A, Point B, Circle c) {
    double d = Dist_point_to_line(c.o, A, B);
    if (sgn(d - c.r) == 0) return 0;
    if (sgn(d - c.r) > 0) return -1;
    return 1;
}

// 求直线与圆的交点（Intersection_line_circle） Need: (-, +, *P, *D, /), sgn()
// 直线与圆相交, 返回两点
// 直线与圆相切, 返回两个一样的相切点
pair<Point, Point> Intersection_line_circle(Point A, Point B, Circle c) {
    Vector AB = B - A;
    Vector pr = A + AB * ((c.o - A) * AB / (AB * AB));
    double base = sqrt(c.r * c.r - ((pr - c.o) * (pr - c.o)));
    
    if (sgn(base) == 0) return make_pair(pr, pr);

    Vector e = AB / sqrt(AB * AB);
    return make_pair(pr + e * base, pr - e * base);
}

// 圆与圆的位置关系（Circle_with_circle） Need: dist()
// 相离, 返回 -1
// 外切, 返回 0
// 内切(A 包含 B), 返回 1
// 内切(B 包含 A), 返回 2
// 内含(A 包含 B), 返回 3
// 内含(B 包含 A), 返回 4
// 相交, 返回 5
int Circle_with_circle(Circle A, Circle B) {
    double len1 = dist(A.o, B.o);
    double len2 = A.r + B.r;
    if (sgn(len1 - len2) > 0) return -1;
    if (sgn(len1 - len2) == 0) return 0;
    if (sgn(len1 + len2 - 2 * A.r) == 0) return 1;
    if (sgn(len1 + len2 - 2 * B.r) == 0) return 2;
    if (sgn(len1 + len2 - 2 * A.r) < 0) return 3;
    if (sgn(len1 + len2 - 2 * B.r) < 0) return 4;
    return 5;
}


// 圆与圆的交点（Intersection_circle_circle）Need: (-, +), len()
// 相交, 返回两点坐标
// 相切, 返回两个一样的相切点
// 要先判断是否相交或相切再调用
pair<Point, Point> Intersection_circle_circle(Circle A, Circle B) {
    Vector AB = B.o - A.o;
    double d = len(AB);
    double a = acos((A.r * A.r + d * d - B.r * B.r) / (2.0 * A.r * d));
    double t = atan2(AB.y, AB.x);
    Vector x(A.r * cos(t + a), A.r * sin(t + a));
    Vector y(A.r * cos(t - a), A.r * sin(t - a));
    return make_pair(A.o + x, A.o + y);
}

// 求圆外一点对圆的两个切点（TangentPoint_point_circle Need: (-, *, ^, +), dist()
// 返回两个切点坐标
// 一定要先判断点在圆外, 然后再调用
pair<Point, Point> TangentPoint_point_circle(Point p, Circle c) {
    double d = dist(p, c.o);
    double l = sqrt(d * d - c.r * c.r);
    Vector e = (c.o - p) / d;
    double angle = asin(c.r / d);

    Vector t1(sin(angle), cos(angle));
    Vector t2(sin(-angle), cos(-angle));
    Vector e1(e ^ t1, e * t1);
    Vector e2(e ^ t2, e * t2);
    e1 = e1 * l + p;
    e2 = e2 * l + p;
    return make_pair(e1, e2);
}


// 求三角形的外接圆（get_circumcircle）Need: dist()
Circle get_circumcircle(Point A, Point B, Point C) {
    double Bx = B.x - A.x, By = B.y - A.y;
    double Cx = C.x - A.x, Cy = C.y - A.y;
    double D = 2 * (Bx * Cy - By * Cx);

    double x = (Cy * (Bx * Bx + By * By) - By * (Cx * Cx + Cy * Cy)) / D + A.x;
    double y = (Bx * (Cx * Cx + Cy * Cy) - Cx * (Bx * Bx + By * By)) / D + A.y;
    Point P(x, y);
    return Circle(P, dist(A, P));
}

//求三角形的内切圆（get_incircle） Need: (*D, /), dist(), Dist_point_to_line()
Circle get_incircle(Point A, Point B, Point C) {
    double a = dist(B, C);
    double b = dist(A, C);
    double c = dist(A, B);
    Point p = (A * a + B * b + C * c) / (a + b + c);
    return Circle(p, Dist_point_to_line(p, A, B));
}

//网格
// 求线段上整点个数（IntegerPoint_on_seg)要保证传入的点是整点
int IntegerPoint_on_seg(Point A, Point B) {
    int x = abs(A.x - B.x);
    int y = abs(A.y - B.y);
    if (x == 0 || y == 0) return 1;
    return __gcd(x, y) + 1;	// 包含端点
    return __gcd(x, y) - 1;	// 不包含端点
}

// 求多边形上整点个数（IntegerPoint_on_polygon） 
//返回多边形边上整点的个数
// 点需要是顺时针(逆时针)给出
// p[] 下标从 0 开始, 长度为 n
int IntegerPoint_on_polygon(Point *p, int n) {
    int res = 0;
    for (int i = 0, j = n - 1; i < n; j = i++) {
        int x = abs(p[i].x - p[j].x);
        int y = abs(p[i].y - p[j].y);
        res += __gcd(x, y);
    }
    return res;
}

//多边形内整点个数（IntegerPoint_in_polygon）Need: Polygon_area(), IntegerPoint_on_polygon()
//皮克定理（Pick‘s Theorem）：任一顶点在网格上的封闭多边形，面积为A ，内部格点数为I ，边界上格点数为B。那么有A=I+(1/2)B-1
//返回不包括边界的, 多边形内整点个数
int IntegerPoint_in_polygon(Point *p, int n) {
    double A = Polygon_area(p, n);
    double B = IntegerPoint_on_polygon(p, n);
    return A - B / 2 + 1;
}