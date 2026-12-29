#include "second_largest_digit.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(2, second_highest("dfa12321afd"));
    CHECK_INT(-1, second_highest("abc1111"));
    CHECK_INT(-1, second_highest("xyz"));
    CHECK_INT(8, second_highest("8a9"));
    CHECK_INT(0, second_highest("ck077"));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
