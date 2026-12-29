#include "partition_equal_subset_sum.h"
#include "test.h"

TEST(examples) {
    CHECK(can_partition(INTS(1, 5, 11, 5)));
    CHECK(!can_partition(INTS(1, 2, 3, 5)));
    CHECK(!can_partition(INTS(1)));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
