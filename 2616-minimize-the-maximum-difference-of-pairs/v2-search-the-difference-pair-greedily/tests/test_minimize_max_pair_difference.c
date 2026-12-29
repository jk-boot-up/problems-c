#include "minimize_max_pair_difference.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(1, minimize_max(INTS(10, 1, 2, 7, 1, 3), 2));
    CHECK_INT(0, minimize_max(INTS(4, 2, 1, 2), 1));
    CHECK_INT(0, minimize_max(INTS(1, 5), 0));
    CHECK_INT(3, minimize_max(INTS(10, 1, 2, 7, 1, 3), 3));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
