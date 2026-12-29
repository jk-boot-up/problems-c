#include "biggest_rhombus_sums.h"
#include "vec.h"
#include "test.h"

TEST(examples) {
    CHECK_VEC("[228,216,211]", get_biggest_three(GRID(5, {3, 4, 5, 1, 3}, {3, 3, 4, 2, 3}, {20, 30, 200, 40, 10}, {1, 5, 5, 4, 1},
                                                      {4, 3, 2, 2, 5})));
    CHECK_VEC("[20,9,8]", get_biggest_three(GRID(3, {1, 2, 3}, {4, 5, 6}, {7, 8, 9})));
    CHECK_VEC("[7]", get_biggest_three(GRID(3, {7, 7, 7})));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
