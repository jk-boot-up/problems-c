#include "count_range_sums.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(3, count_range_sum(INTS(-2, 5, -1), -2, 2));
    CHECK_INT(1, count_range_sum(INTS(0), 0, 0));
    CHECK_INT(0, count_range_sum(INTS(2147483647, 2147483647), -5, 5));
    CHECK_INT(6, count_range_sum(INTS(0, 0, 0), 0, 0));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
