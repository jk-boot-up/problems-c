#include "spiral_matrix_ii.h"
#include "test.h"

TEST(examples) {
    int three[3][3], one[1][1], four[4][4];
    generate_matrix(3, three);
    CHECK_GRID(three, 1, 2, 3, 8, 9, 4, 7, 6, 5);
    generate_matrix(1, one);
    CHECK_GRID(one, 1);
    generate_matrix(4, four);
    CHECK_GRID(four, 1, 2, 3, 4, 12, 13, 14, 5, 11, 16, 15, 6, 10, 9, 8, 7);
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
