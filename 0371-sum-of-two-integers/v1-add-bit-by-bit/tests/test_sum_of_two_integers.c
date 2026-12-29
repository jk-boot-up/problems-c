#include "sum_of_two_integers.h"
#include "test.h"

TEST(sums) {
    CHECK_INT(3, get_sum(1, 2));
    CHECK_INT(5, get_sum(2, 3));
    CHECK_INT(0, get_sum(-1, 1));
    CHECK_INT(-20, get_sum(-12, -8));
    CHECK_INT(1, get_sum(1000, -999));
}

int main(void) {
    RUN(sums);
    return test_failures != 0;
}
