#include "longest_nice_subarray.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(3, longest_nice_subarray(INTS(1, 3, 8, 48, 10)));
    CHECK_INT(1, longest_nice_subarray(INTS(3, 1, 5, 11, 13)));
    CHECK_INT(4, longest_nice_subarray(INTS(8, 1, 2, 4, 7)));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
