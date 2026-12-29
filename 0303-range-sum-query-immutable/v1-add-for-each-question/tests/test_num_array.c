#include "num_array.h"
#include "test.h"

TEST(example) {
    NumArray *a = num_array_create(INTS(-2, 0, 3, -5, 2, -1));
    CHECK_INT(1, num_array_sum_range(a, 0, 2));
    CHECK_INT(-1, num_array_sum_range(a, 2, 5));
    CHECK_INT(-3, num_array_sum_range(a, 0, 5));
    CHECK_INT(3, num_array_sum_range(a, 2, 2));
    num_array_free(a);
}

int main(void) {
    RUN(example);
    return test_failures != 0;
}
