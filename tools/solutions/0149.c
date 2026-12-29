//// h
/* Returns the most points (all different) that lie on one straight line. */
int max_points(int (*points)[2], int n);
//// v1
int max_points(int (*points)[2], int n) {
    int best = imin(n, 2);
    for (int i = 0; i < n; i++) {
        for (int j = i + 1; j < n; j++) {
            long long dx = points[j][0] - points[i][0], dy = points[j][1] - points[i][1];
            int count = 2;
            for (int k = j + 1; k < n; k++) {
                if (dx * (points[k][1] - points[i][1]) == dy * (points[k][0] - points[i][0])) count++;
            }
            best = imax(best, count);
        }
    }
    return best;
}
//// v2
static int gcd(int a, int b) {
    return b == 0 ? a : gcd(b, a % b);
}

int max_points(int (*points)[2], int n) {
    int best = 1;
    for (int i = 0; i < n; i++) {
        HashMap slopes = {0}; /* reduced direction -> number of points in it */
        for (int j = i + 1; j < n; j++) {
            int dx = points[j][0] - points[i][0], dy = points[j][1] - points[i][1];
            int g = gcd(abs(dx), abs(dy));
            dx /= g;
            dy /= g;
            if (dx < 0 || (dx == 0 && dy < 0)) { /* opposite directions are the same line */
                dx = -dx;
                dy = -dy;
            }
            long long count = ++*map_at(&slopes, dx * 1000003LL + dy);
            best = imax(best, 1 + (int)count);
        }
        map_free(&slopes);
    }
    return best;
}
//// test
TEST(diagonal) {
    CHECK_INT(3, max_points(ROWS(2, {1, 1}, {2, 2}, {3, 3})));
}

TEST(mixed) {
    CHECK_INT(4, max_points(ROWS(2, {1, 1}, {3, 2}, {5, 3}, {4, 1}, {2, 3}, {1, 4})));
}

TEST(vertical_and_single) {
    CHECK_INT(3, max_points(ROWS(2, {0, 0}, {0, 5}, {0, -3}, {1, 1})));
    CHECK_INT(1, max_points(ROWS(2, {7, 7})));
}
