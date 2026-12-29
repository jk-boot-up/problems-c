#include "non_overlapping_intervals.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(1, erase_overlap_intervals(ROWS(2, {1, 2}, {2, 3}, {3, 4}, {1, 3})));
    CHECK_INT(2, erase_overlap_intervals(ROWS(2, {1, 2}, {1, 2}, {1, 2})));
    CHECK_INT(0, erase_overlap_intervals(ROWS(2, {1, 2}, {2, 3})));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
