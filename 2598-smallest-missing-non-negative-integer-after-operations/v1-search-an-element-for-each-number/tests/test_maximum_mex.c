#include "maximum_mex.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(4, find_smallest_integer(INTS(1, -10, 7, 13, 6, 8), 5));
    CHECK_INT(2, find_smallest_integer(INTS(1, -10, 7, 13, 6, 8), 7));
    CHECK_INT(3, find_smallest_integer(INTS(5, 5, 5), 1));
    CHECK_INT(0, find_smallest_integer(INTS(1), 2));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
