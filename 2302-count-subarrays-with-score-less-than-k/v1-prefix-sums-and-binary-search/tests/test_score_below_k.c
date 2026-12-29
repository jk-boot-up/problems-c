#include "score_below_k.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(6, count_subarrays(INTS(2, 1, 4, 3, 5), 10));
    CHECK_INT(5, count_subarrays(INTS(1, 1, 1), 5));
    CHECK_INT(0, count_subarrays(INTS(3, 4), 1));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
