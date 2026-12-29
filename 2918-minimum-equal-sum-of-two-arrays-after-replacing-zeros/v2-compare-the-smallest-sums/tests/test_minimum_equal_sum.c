#include "minimum_equal_sum.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(12, min_sum(INTS(3, 2, 0, 1, 0), INTS(6, 5, 0)));
    CHECK_INT(-1, min_sum(INTS(2, 0, 2, 0), INTS(1, 4)));
    CHECK_INT(5, min_sum(INTS(1, 4), INTS(5)));
    CHECK_INT(8, min_sum(INTS(0, 1), INTS(8)));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
