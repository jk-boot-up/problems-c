#include "partition_for_maximum_sum.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(84, max_sum_after_partitioning(INTS(1, 15, 7, 9, 2, 5, 10), 3));
    CHECK_INT(83, max_sum_after_partitioning(INTS(1, 4, 1, 5, 7, 3, 6, 1, 9, 9, 3), 4));
    CHECK_INT(1, max_sum_after_partitioning(INTS(1), 1));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
