//// h
/* Rectangle a has the corners (ax1, ay1) and (ax2, ay2), b likewise. Returns the area covered by at least one of them. */
int compute_area(int ax1, int ay1, int ax2, int ay2, int bx1, int by1, int bx2, int by2);
//// v1
int compute_area(int ax1, int ay1, int ax2, int ay2, int bx1, int by1, int bx2, int by2) {
    int xs[] = {ax1, ax2, bx1, bx2}, ys[] = {ay1, ay2, by1, by2}, area = 0;
    sort_ints(xs, 4);
    sort_ints(ys, 4);
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            bool in_a = ax1 <= xs[i] && xs[i] < ax2 && ay1 <= ys[j] && ys[j] < ay2;
            bool in_b = bx1 <= xs[i] && xs[i] < bx2 && by1 <= ys[j] && ys[j] < by2;
            if (in_a || in_b) area += (xs[i + 1] - xs[i]) * (ys[j + 1] - ys[j]);
        }
    }
    return area;
}
//// v2
int compute_area(int ax1, int ay1, int ax2, int ay2, int bx1, int by1, int bx2, int by2) {
    int a = (ax2 - ax1) * (ay2 - ay1), b = (bx2 - bx1) * (by2 - by1);
    int w = imax(0, imin(ax2, bx2) - imax(ax1, bx1)); /* size of the overlap */
    int h = imax(0, imin(ay2, by2) - imax(ay1, by1));
    return a + b - w * h;
}
//// test
TEST(examples) {
    CHECK_INT(45, compute_area(-3, 0, 3, 4, 0, -1, 9, 2));
    CHECK_INT(16, compute_area(-2, -2, 2, 2, -2, -2, 2, 2));
    CHECK_INT(2, compute_area(0, 0, 1, 1, 2, 2, 3, 3));
    CHECK_INT(2, compute_area(0, 0, 1, 1, 1, 0, 2, 1));
}
