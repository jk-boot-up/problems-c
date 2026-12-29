#include "single_number_ii.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(3, single_number(INTS(2, 2, 3, 2)));
    CHECK_INT(99, single_number(INTS(0, 1, 0, 1, 0, 1, 99)));
}

TEST(negative) {
    CHECK_INT(-4, single_number(INTS(-2, -2, 1, 1, -4, 1, -2)));
}

int main(void) {
    RUN(examples);
    RUN(negative);
    return test_failures != 0;
}
