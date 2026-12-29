#include "three_sum_multiplicity.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(20, three_sum_multi(INTS(1, 1, 2, 2, 3, 3, 4, 4, 5, 5), 8));
    CHECK_INT(12, three_sum_multi(INTS(1, 1, 2, 2, 2, 2), 5));
    CHECK_INT(1, three_sum_multi(INTS(2, 1, 3), 6));
    CHECK_INT(4, three_sum_multi(INTS(0, 0, 0, 0), 0));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
