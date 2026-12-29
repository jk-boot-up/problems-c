#include "covered_intervals.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(2, remove_covered_intervals(ROWS(2, {1, 4}, {3, 6}, {2, 8})));
    CHECK_INT(1, remove_covered_intervals(ROWS(2, {1, 4}, {2, 3})));
    CHECK_INT(1, remove_covered_intervals(ROWS(2, {1, 2}, {1, 4}, {3, 4})));
    CHECK_INT(2, remove_covered_intervals(ROWS(2, {1, 3}, {3, 5})));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
