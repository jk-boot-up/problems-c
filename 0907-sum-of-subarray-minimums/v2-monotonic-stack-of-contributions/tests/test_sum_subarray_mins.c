#include "sum_subarray_mins.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(17, sum_subarray_mins(INTS(3, 1, 2, 4)));
    CHECK_INT(444, sum_subarray_mins(INTS(11, 81, 94, 43, 3)));
    CHECK_INT(12, sum_subarray_mins(INTS(2, 2, 2)));
    CHECK_INT(5, sum_subarray_mins(INTS(5)));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
