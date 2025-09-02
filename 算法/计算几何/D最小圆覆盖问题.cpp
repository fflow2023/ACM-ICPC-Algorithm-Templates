/*在一个平面上有n个点，求一个半径最小的圆，能覆盖所有的点 
随机增量法O(n) */

// Need: (+, /), sgn(), dist(), get_circumcircle()

// p[] 下标从 0 开始, 长度为 n
Circle get_min_circle(Point *p, int n) {
    // 随机化, 防止被卡
    for (int i = 0; i < n; i++) swap(p[rand() % n], p[rand() % n]);
    
    Point o = p[0];
    double r = 0;

    for (int i = 0; i < n; i++) {
        if (sgn(dist(o, p[i]) - r) <= 0) continue;
        o = (p[i] + p[0]) / 2;
        r = dist(p[i], p[0]) / 2;
        for (int j = 1; j < i; j++) {
            if (sgn(dist(o, p[j]) - r) <= 0) continue;
            o = (p[i] + p[j]) / 2;
            r = dist(p[i], p[j]) / 2;
            for (int k = 0; k < j; k++) {
                if (sgn(dist(o, p[k]) - r) <= 0) continue;
                o = get_circumcircle(p[i], p[j], p[k]).o;
                r = dist(o, p[i]);
            }
        }
    }
    return Circle(o, r);
}
