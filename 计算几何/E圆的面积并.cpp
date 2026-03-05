/* 求平面上n个圆的面积并 格林公式n^2logn */
#include <bits/stdc++.h>
using namespace std;

const int N = 1010;
const double eps = 1e-8;
const double PI = acos(-1.0);
inline int sgn(double x) { return x < -eps ? -1 : x > eps; }

typedef struct Point {
    double x, y;
    Point(double xx = 0, double yy = 0): x(xx), y(yy){}
    Point operator-(const Point &B) const { return Point(x - B.x, y - B.y); }
    double operator*(const Point &B) const { return x * B.x + y * B.y; }
    bool operator< (const Point &B) const { return x < B.x || (x == B.x && y < B.y); }
    bool operator== (const Point &B) const { return !sgn(x - B.x) && !sgn(y - B.y); }
} Vector;
double dist(Point a, Point b) { return sqrt((a - b) * (a - b)); }

struct Circle {
    Point o;
    double r;
    Circle(Point oo = Point(), double rr = 0):o(oo), r(rr){}
    bool operator<(const Circle &B) const { return o < B.o || o == B.o && r < B.r; }
    bool operator==(const Circle &B) const { return o == B.o && !sgn(r - B.r); }
};

Circle c[N];
pair<double, int> st[N << 1];
int n;

double cal(int x) {
    int top = 0, cnt = 0;
    for (int i = 1; i <= n; i++) {
        if (i == x) continue;
        double dis = dist(c[i].o, c[x].o);
        double r1 = c[x].r, r2 = c[i].r;
        if (sgn(r1 + dis - r2) <= 0) return 0.0;
        if (sgn(r2 + dis - r1) <= 0 || sgn(r2 + r1 - dis) <= 0) continue;
        double del = acos((r1 * r1 + dis * dis - r2 * r2) / (2 * r1 * dis));
        double angle = atan2(c[i].o.y - c[x].o.y, c[i].o.x - c[x].o.x);
        double l = angle - del, r = angle + del;
        if (sgn(l + PI) < 0) l += 2 * PI;
        if (sgn(r - PI) >= 0) r -= 2 * PI;
        if (sgn(l - r) > 0) cnt++;
        st[++top] = {l, 1}, st[++top] = {r, -1};
    }

    st[0] = {-PI, 0}, st[++top] = {PI, 0};
    sort(st + 1, st + top + 1);
    double res = 0;
    for (int i = 1; i <= top; cnt += st[i++].second) {
        if (cnt) continue;
        Point o = c[x].o;
        double r = c[x].r, t1 = st[i - 1].first, t2 = st[i].first;
        res += r * (r * (t2 - t1) + o.x * (sin(t2) - sin(t1)) - o.y * (cos(t2) - cos(t1)));
    }
    return res;
}

double get_area() {
    sort(c + 1, c + n + 1);
    n = unique(c + 1, c + n + 1) - c - 1;
    double ans = 0;
    for (int i = 1; i <= n; i++) ans += cal(i);
    return ans / 2;
}

int main() {
    cin >> n;
    for (int i = 1; i <= n; i++) scanf("%lf%lf%lf", &c[i].o.x, &c[i].o.y, &c[i].r);
    printf("%.3lf\n", get_area());

    return 0;
}
