#include "k_beauty.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(2, divisor_substrings(240, 2));
    CHECK_INT(2, divisor_substrings(430043, 2));
    CHECK_INT(1, divisor_substrings(7, 1));
    CHECK_INT(1, divisor_substrings(1000000000, 10));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
