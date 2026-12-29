#include "diagonal_traverse.h"
#include "test.h"

TEST(examples) {
    int out[9];
    find_diagonal_order(GRID(3, {1, 2, 3}, {4, 5, 6}, {7, 8, 9}), out);
    CHECK_ARR(out, 9, 1, 2, 4, 7, 5, 3, 6, 8, 9);
    find_diagonal_order(GRID(2, {1, 2}, {3, 4}), out);
    CHECK_ARR(out, 4, 1, 2, 3, 4);
    find_diagonal_order(GRID(3, {1, 2, 3}), out);
    CHECK_ARR(out, 3, 1, 2, 3);
    find_diagonal_order(GRID(1, {1}, {2}, {3}), out);
    CHECK_ARR(out, 3, 1, 2, 3);
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
