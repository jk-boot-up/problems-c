#include "continuous_subarray_sum.h"
#include "test.h"

TEST(examples) {
    CHECK(check_subarray_sum(INTS(23, 2, 4, 6, 7), 6));
    CHECK(check_subarray_sum(INTS(23, 2, 6, 4, 7), 6));
    CHECK(!check_subarray_sum(INTS(23, 2, 6, 4, 7), 13));
}

TEST(edge_cases) {
    CHECK(!check_subarray_sum(INTS(0), 1));
    CHECK(check_subarray_sum(INTS(0, 0), 1));
    CHECK(check_subarray_sum(INTS(5, 0, 0, 0), 3));
    CHECK(!check_subarray_sum(INTS(1, 0), 2));
    CHECK(!check_subarray_sum(INTS(1000000000, 1000000000, 1000000000), INT_MAX));
}

int main(void) {
    RUN(examples);
    RUN(edge_cases);
    return test_failures != 0;
}
