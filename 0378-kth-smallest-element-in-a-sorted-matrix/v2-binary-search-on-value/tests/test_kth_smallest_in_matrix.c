#include "kth_smallest_in_matrix.h"
#include "test.h"

TEST(examples) {
    int three[3][3] = {{1, 5, 9}, {10, 11, 13}, {12, 13, 15}}, one[1][1] = {{-5}}, two[2][2] = {{1, 2}, {1, 3}};
    CHECK_INT(13, kth_smallest(3, three, 8));
    CHECK_INT(-5, kth_smallest(1, one, 1));
    CHECK_INT(1, kth_smallest(2, two, 2));
    CHECK_INT(1, kth_smallest(3, three, 1));
    CHECK_INT(15, kth_smallest(3, three, 9));
}

TEST(extremes) {
    int m[2][2] = {{-1000000000, 1000000000}, {1000000000, 1000000000}};
    CHECK_INT(-1000000000, kth_smallest(2, m, 1));
    CHECK_INT(1000000000, kth_smallest(2, m, 2));
}

int main(void) {
    RUN(examples);
    RUN(extremes);
    return test_failures != 0;
}
