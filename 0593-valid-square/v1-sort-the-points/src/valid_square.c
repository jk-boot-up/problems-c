#include "valid_square.h"

#include <stdbool.h>
#include <stdlib.h>

#include "util.h"

static int cmp_point(const void *a, const void *b) {
    int x = cmp_int(a, b);
    return x != 0 ? x : cmp_int((const int *)a + 1, (const int *)b + 1);
}

/* Returns the squared distance. */
static int square(const int a[2], const int b[2]) {
    int x = a[0] - b[0], y = a[1] - b[1];
    return x * x + y * y;
}

bool valid_square(const int p1[2], const int p2[2], const int p3[2], const int p4[2]) {
    int p[4][2] = {{p1[0], p1[1]}, {p2[0], p2[1]}, {p3[0], p3[1]}, {p4[0], p4[1]}};
    qsort(p, 4, sizeof *p, cmp_point);
    int side = square(p[0], p[1]);
    return side > 0 && side == square(p[1], p[3]) && side == square(p[3], p[2]) && side == square(p[2], p[0])
        && square(p[0], p[3]) == square(p[1], p[2]);
}
