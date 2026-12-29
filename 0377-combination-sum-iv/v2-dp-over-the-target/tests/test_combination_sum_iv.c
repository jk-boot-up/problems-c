#include "combination_sum_iv.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(7, combination_sum4(INTS(1, 2, 3), 4));
    CHECK_INT(0, combination_sum4(INTS(9), 3));
    CHECK_INT(1, combination_sum4(INTS(1), 1));
    CHECK_INT(181997601, combination_sum4(INTS(1, 2, 3), 32));
    CHECK_INT(1132436852, combination_sum4(INTS(2, 1, 3), 35));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
