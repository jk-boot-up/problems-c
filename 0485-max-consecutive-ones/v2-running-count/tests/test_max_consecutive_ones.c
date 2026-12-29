#include "max_consecutive_ones.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(3, find_max_consecutive_ones(INTS(1, 1, 0, 1, 1, 1)));
    CHECK_INT(2, find_max_consecutive_ones(INTS(1, 0, 1, 1, 0, 1)));
    CHECK_INT(0, find_max_consecutive_ones(INTS(0)));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
