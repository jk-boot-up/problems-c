#include "rotate_image.h"
#include "test.h"

TEST(three_by_three) {
    int m[][3] = {{1, 2, 3}, {4, 5, 6}, {7, 8, 9}};
    rotate(3, m);
    CHECK_GRID(m, 7, 4, 1, 8, 5, 2, 9, 6, 3);
}

TEST(four_by_four) {
    int m[][4] = {{5, 1, 9, 11}, {2, 4, 8, 10}, {13, 3, 6, 7}, {15, 14, 12, 16}};
    rotate(4, m);
    CHECK_GRID(m, 15, 13, 2, 5, 14, 3, 4, 1, 12, 6, 8, 9, 16, 7, 10, 11);
}

TEST(single) {
    int m[][1] = {{1}};
    rotate(1, m);
    CHECK_GRID(m, 1);
}

int main(void) {
    RUN(three_by_three);
    RUN(four_by_four);
    RUN(single);
    return test_failures != 0;
}
