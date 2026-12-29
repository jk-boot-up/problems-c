#include "four_intervals.h"
#include "vec.h"
#include "test.h"

TEST(examples) {
    CHECK_VEC("[2,3]", maximum_weight(ROWS(3, {1, 3, 2}, {4, 5, 2}, {1, 5, 5}, {6, 9, 3}, {6, 7, 1}, {8, 9, 1})));
    CHECK_VEC("[1,3,5,6]", maximum_weight(ROWS(3, {5, 8, 1}, {6, 7, 7}, {4, 7, 3}, {9, 10, 6}, {7, 8, 2}, {11, 14, 3},
                                               {3, 5, 5})));
    CHECK_VEC("[0]", maximum_weight(ROWS(3, {1, 5, 4}, {5, 9, 4})));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
