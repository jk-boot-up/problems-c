#include "unique_subarray_sum.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(15, max_sum(INTS(1, 2, 3, 4, 5)));
    CHECK_INT(1, max_sum(INTS(1, 1, 0, 1, 1)));
    CHECK_INT(3, max_sum(INTS(1, 2, -1, -2, 1, 0, -1)));
    CHECK_INT(-5, max_sum(INTS(-100, -5, -5)));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
