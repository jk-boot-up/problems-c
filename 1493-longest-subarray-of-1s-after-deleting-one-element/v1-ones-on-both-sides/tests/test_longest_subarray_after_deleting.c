#include "longest_subarray_after_deleting.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(3, longest_subarray(INTS(1, 1, 0, 1)));
    CHECK_INT(5, longest_subarray(INTS(0, 1, 1, 1, 0, 1, 1, 0, 1)));
    CHECK_INT(2, longest_subarray(INTS(1, 1, 1)));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
