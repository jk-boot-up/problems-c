#include "bounded_maximum.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(3, num_subarray_bounded_max(INTS(2, 1, 4, 3), 2, 3));
    CHECK_INT(7, num_subarray_bounded_max(INTS(2, 9, 2, 5, 6), 2, 8));
    CHECK_INT(0, num_subarray_bounded_max(INTS(1, 1, 9), 2, 8));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
