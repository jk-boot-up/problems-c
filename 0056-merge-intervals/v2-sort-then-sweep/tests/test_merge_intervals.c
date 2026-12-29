#include "merge_intervals.h"
#include "vec.h"
#include "test.h"

TEST(example1) {
    CHECK_VEC2("[[1,6],[8,10],[15,18]]", merge(ROWS(2, {1, 3}, {2, 6}, {8, 10}, {15, 18})));
}

TEST(touching) {
    CHECK_VEC2("[[1,5]]", merge(ROWS(2, {1, 4}, {4, 5})));
}

TEST(unsorted_and_nested) {
    CHECK_VEC2("[[0,5]]", merge(ROWS(2, {2, 3}, {0, 5}, {1, 4})));
}

int main(void) {
    RUN(example1);
    RUN(touching);
    RUN(unsorted_and_nested);
    return test_failures != 0;
}
