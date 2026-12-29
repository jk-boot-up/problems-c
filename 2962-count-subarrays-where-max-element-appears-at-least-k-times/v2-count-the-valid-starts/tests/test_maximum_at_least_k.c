#include "maximum_at_least_k.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(6, count_subarrays(INTS(1, 3, 2, 3, 3), 2));
    CHECK_INT(0, count_subarrays(INTS(1, 4, 2, 1), 3));
    CHECK_INT(6, count_subarrays(INTS(5, 5, 5), 1));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
