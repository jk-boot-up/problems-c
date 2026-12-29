#include "good_subarrays_with_pairs.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(1, count_good(INTS(1, 1, 1, 1, 1), 10));
    CHECK_INT(4, count_good(INTS(3, 1, 4, 3, 2, 2, 4), 2));
    CHECK_INT(0, count_good(INTS(1, 2, 3), 1));
    CHECK_INT(3, count_good(INTS(1, 1, 1), 1));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
