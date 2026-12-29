#include "match_pattern.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(4, count_matching_subarrays(INTS(1, 2, 3, 4, 5, 6), INTS(1, 1)));
    CHECK_INT(2, count_matching_subarrays(INTS(1, 4, 4, 1, 3, 5, 5, 3), INTS(1, 0, -1)));
    CHECK_INT(2, count_matching_subarrays(INTS(3, 3, 2, 2), INTS(0)));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
