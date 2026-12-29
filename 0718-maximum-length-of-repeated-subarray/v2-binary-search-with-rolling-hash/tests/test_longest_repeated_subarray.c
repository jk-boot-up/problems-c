#include "longest_repeated_subarray.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(3, find_length(INTS(1, 2, 3, 2, 1), INTS(3, 2, 1, 4, 7)));
    CHECK_INT(5, find_length(INTS(0, 0, 0, 0, 0), INTS(0, 0, 0, 0, 0)));
    CHECK_INT(0, find_length(INTS(1), INTS(2)));
    CHECK_INT(2, find_length(INTS(0, 1, 1, 1, 1), INTS(1, 0, 1, 0, 1)));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
