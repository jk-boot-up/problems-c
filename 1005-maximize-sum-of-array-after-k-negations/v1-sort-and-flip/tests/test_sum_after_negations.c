#include "sum_after_negations.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(5, largest_sum_after_k_negations(INTS(4, 2, 3), 1));
    CHECK_INT(6, largest_sum_after_k_negations(INTS(3, -1, 0, 2), 3));
    CHECK_INT(13, largest_sum_after_k_negations(INTS(2, -3, -1, 5, -4), 2));
    CHECK_INT(3, largest_sum_after_k_negations(INTS(-2, -3, 2), 3));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
