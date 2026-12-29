#include "minimize_max_pair_sum.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(7, min_pair_sum(INTS(3, 5, 2, 3)));
    CHECK_INT(8, min_pair_sum(INTS(3, 5, 4, 2, 4, 6)));
    CHECK_INT(2, min_pair_sum(INTS(1, 1)));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
