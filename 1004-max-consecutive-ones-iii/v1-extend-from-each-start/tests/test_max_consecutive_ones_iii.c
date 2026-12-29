#include "max_consecutive_ones_iii.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(6, longest_ones(INTS(1, 1, 1, 0, 0, 0, 1, 1, 1, 1, 0), 2));
    CHECK_INT(10, longest_ones(INTS(0, 0, 1, 1, 0, 0, 1, 1, 1, 0, 1, 1, 0, 0, 0, 1, 1, 1, 1), 3));
    CHECK_INT(0, longest_ones(INTS(0, 0), 0));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
