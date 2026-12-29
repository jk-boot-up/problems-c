#include "subarrays_k_distinct.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(7, subarrays_with_k_distinct(INTS(1, 2, 1, 2, 3), 2));
    CHECK_INT(3, subarrays_with_k_distinct(INTS(1, 2, 1, 3, 4), 3));
    CHECK_INT(1, subarrays_with_k_distinct(INTS(1), 1));
    CHECK_INT(6, subarrays_with_k_distinct(INTS(2, 2, 2), 1));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
