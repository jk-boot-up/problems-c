#include "at_most_k_frequency.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(6, max_subarray_length(INTS(1, 2, 3, 1, 2, 3, 1, 2), 2));
    CHECK_INT(2, max_subarray_length(INTS(1, 2, 1, 2, 1, 2, 1, 2), 1));
    CHECK_INT(4, max_subarray_length(INTS(5, 5, 5, 5, 5, 5, 5), 4));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
