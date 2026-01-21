#include <bits/stdc++.h>
using namespace std;
struct Point {
    double x, y;
};
double dist(Point a, Point b) {
    return sqrt((a.x - b.x)*(a.x - b.x) + (a.y - b.y)*(a.y - b.y));
}
bool cmpX(Point a, Point b) {
    return a.x < b.x;
}
bool cmpY(Point a, Point b) {
    return a.y < b.y;
}
double bruteForce(vector<Point> &p, int l, int r, Point &p1, Point &p2) {
    double mn = 1e18;
    for (int i = l; i <= r; i++) {
        for (int j = i + 1; j <= r; j++) {
            double d = dist(p[i], p[j]);
            if (d < mn) {
                mn = d;
                p1 = p[i];
                p2 = p[j];
            }
        }
    }
    return mn;
}
double stripClosest(vector<Point> &strip, double d, Point &p1, Point &p2) {
    sort(strip.begin(), strip.end(), cmpY);
    double mn = d;
    for (int i = 0; i < (int)strip.size(); i++) {
        for (int j = i + 1; j < (int)strip.size() &&
             (strip[j].y - strip[i].y) < mn; j++) {

            double dd = dist(strip[i], strip[j]);
            if (dd < mn) {
                mn = dd;
                p1 = strip[i];
                p2 = strip[j];
            }
        }
    }
    return mn;
}
double closestUtil(vector<Point> &p, int l, int r, Point &p1, Point &p2) {
    if (r - l <= 3)
        return bruteForce(p, l, r, p1, p2);
    int mid = (l + r) / 2;
    Point midPoint = p[mid];
    Point lp1, lp2, rp1, rp2;
    double dl = closestUtil(p, l, mid, lp1, lp2);
    double dr = closestUtil(p, mid + 1, r, rp1, rp2);
    double d;
    if (dl < dr) {
        d = dl; p1 = lp1; p2 = lp2;
    } else {
        d = dr; p1 = rp1; p2 = rp2;
    }
    vector<Point> strip;
    for (int i = l; i <= r; i++) {
        if (fabs(p[i].x - midPoint.x) < d)
            strip.push_back(p[i]);
    }
    Point sp1, sp2;
    double ds = stripClosest(strip, d, sp1, sp2);
    if (ds < d) {
        p1 = sp1; p2 = sp2;
        return ds;
    }
    return d;
}
int main() {
    vector<Point> points;
    double arr[16][2] = {
        {9,3},{2,6},{15,3},{5,1},{1,2},{12,4},{7,2},{4,7},
        {16,5},{3,3},{10,5},{6,4},{14,6},{8,6},{11,1},{13,2}
    };
    for (int i = 0; i < 16; i++) {
        Point p;
        p.x = arr[i][0];
        p.y = arr[i][1];
        points.push_back(p);
    }
    sort(points.begin(), points.end(), cmpX);
    Point p1, p2;
    double ans = closestUtil(points, 0, points.size() - 1, p1, p2);
    cout << "Closest Pair: (" << p1.x << "," << p1.y << ") and ("
         << p2.x << "," << p2.y << ")\n";
    cout << "Minimum Distance: " << ans << endl;
    return 0;
}
