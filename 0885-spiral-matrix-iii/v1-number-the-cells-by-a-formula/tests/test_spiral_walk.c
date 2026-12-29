#include "spiral_walk.h"
#include "test.h"

TEST(examples) {
    int a[4][2], b[1][2], c[9][2], d[30][2];
    spiral_matrix_iii(1, 4, 0, 0, a);
    CHECK_ARR(a[0], 8, 0, 0, 0, 1, 0, 2, 0, 3);
    spiral_matrix_iii(1, 1, 0, 0, b);
    CHECK_ARR(b[0], 2, 0, 0);
    spiral_matrix_iii(3, 3, 1, 1, c);
    CHECK_ARR(c[0], 18, 1, 1, 1, 2, 2, 2, 2, 1, 2, 0, 1, 0, 0, 0, 0, 1, 0, 2);
    spiral_matrix_iii(5, 6, 1, 4, d);
    CHECK_ARR(d[29], 2, 0, 0);
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
