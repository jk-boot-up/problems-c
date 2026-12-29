#include "subset_xor_totals.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(6, subset_xor_sum(INTS(1, 3)));
    CHECK_INT(28, subset_xor_sum(INTS(5, 1, 6)));
    CHECK_INT(480, subset_xor_sum(INTS(3, 4, 5, 6, 7, 8)));
    CHECK_INT(7, subset_xor_sum(INTS(7)));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
