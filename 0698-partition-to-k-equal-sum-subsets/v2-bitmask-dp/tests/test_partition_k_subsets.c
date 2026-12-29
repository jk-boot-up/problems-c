#include "partition_k_subsets.h"
#include "test.h"

TEST(examples) {
    CHECK(can_partition_k_subsets(INTS(4, 3, 2, 3, 5, 2, 1), 4));
    CHECK(!can_partition_k_subsets(INTS(1, 2, 3, 4), 3));
    CHECK(can_partition_k_subsets(INTS(2, 2, 2, 2), 2));
    CHECK(!can_partition_k_subsets(INTS(1, 1, 1, 6), 3));
    CHECK(can_partition_k_subsets(INTS(5), 1));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
