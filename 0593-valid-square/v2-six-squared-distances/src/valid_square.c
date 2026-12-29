#include "valid_square.h"

#include <stdbool.h>

#include "util.h"

/* Returns the squared distance. */
static int square(const int a[2], const int b[2]) {
    int x = a[0] - b[0], y = a[1] - b[1];
    return x * x + y * y;
}

bool valid_square(const int p1[2], const int p2[2], const int p3[2], const int p4[2]) {
    int d[] = {square(p1, p2), square(p1, p3), square(p1, p4), square(p2, p3), square(p2, p4), square(p3, p4)};
    sort_ints(d, 6);
    return d[0] > 0 && d[0] == d[3] && d[4] == 2 * d[0] && d[5] == 2 * d[0];
}
