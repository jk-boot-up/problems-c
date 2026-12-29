#include "target_sum.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(5, find_target_sum_ways(INTS(1, 1, 1, 1, 1), 3));
    CHECK_INT(1, find_target_sum_ways(INTS(1), 1));
}

TEST(zeros) {
    CHECK_INT(4, find_target_sum_ways(INTS(0, 0, 1), 1));
    CHECK_INT(0, find_target_sum_ways(INTS(1), 2));
}

int main(void) {
    RUN(examples);
    RUN(zeros);
    return test_failures != 0;
}
