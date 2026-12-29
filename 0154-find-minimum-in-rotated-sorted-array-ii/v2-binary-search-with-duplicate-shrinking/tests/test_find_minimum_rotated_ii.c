#include "find_minimum_rotated_ii.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(1, find_min(INTS(1, 3, 5)));
    CHECK_INT(0, find_min(INTS(2, 2, 2, 0, 1)));
    CHECK_INT(1, find_min(INTS(3, 1, 3)));
    CHECK_INT(1, find_min(INTS(1, 1, 1, 1)));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
