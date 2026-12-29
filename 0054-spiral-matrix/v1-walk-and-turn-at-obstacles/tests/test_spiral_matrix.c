#include "spiral_matrix.h"
#include "test.h"

TEST(square) {
    int *out = spiral_order(GRID(3, {1, 2, 3}, {4, 5, 6}, {7, 8, 9}));
    CHECK_ARR(out, 9, 1, 2, 3, 6, 9, 8, 7, 4, 5);
    free(out);
}

TEST(wide) {
    int *out = spiral_order(GRID(4, {1, 2, 3, 4}, {5, 6, 7, 8}, {9, 10, 11, 12}));
    CHECK_ARR(out, 12, 1, 2, 3, 4, 8, 12, 11, 10, 9, 5, 6, 7);
    free(out);
}

TEST(single_column) {
    int *out = spiral_order(GRID(1, {1}, {2}, {3}));
    CHECK_ARR(out, 3, 1, 2, 3);
    free(out);
}

int main(void) {
    RUN(square);
    RUN(wide);
    RUN(single_column);
    return test_failures != 0;
}
