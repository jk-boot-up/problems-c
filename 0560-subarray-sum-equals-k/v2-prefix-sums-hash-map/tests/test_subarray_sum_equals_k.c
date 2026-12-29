#include "subarray_sum_equals_k.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(2, subarray_sum(INTS(1, 1, 1), 2));
    CHECK_INT(2, subarray_sum(INTS(1, 2, 3), 3));
}

TEST(negatives) {
    CHECK_INT(4, subarray_sum(INTS(1, -1, 1, -1), 0));
}

int main(void) {
    RUN(examples);
    RUN(negatives);
    return test_failures != 0;
}
