#include "transpose_matrix.h"
#include "test.h"

TEST(examples) {
    int a[3][3], b[3][2], c[1][1];
    transpose(GRID(3, {1, 2, 3}, {4, 5, 6}, {7, 8, 9}), a);
    CHECK_GRID(a, 1, 4, 7, 2, 5, 8, 3, 6, 9);
    transpose(GRID(3, {1, 2, 3}, {4, 5, 6}), b);
    CHECK_GRID(b, 1, 4, 2, 5, 3, 6);
    transpose(GRID(1, {7}), c);
    CHECK_GRID(c, 7);
}

TEST(larger_than_a_block) {
    int matrix[40][70], out[70][40];
    for (int i = 0; i < 40 * 70; i++) matrix[i / 70][i % 70] = i;
    transpose(40, 70, matrix, out);
    for (int i = 0; i < 40 * 70; i++) CHECK_INT(i, out[i % 70][i / 70]);
}

int main(void) {
    RUN(examples);
    RUN(larger_than_a_block);
    return test_failures != 0;
}
