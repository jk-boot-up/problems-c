#include "single_number.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(1, single_number(INTS(2, 2, 1)));
    CHECK_INT(4, single_number(INTS(4, 1, 2, 1, 2)));
    CHECK_INT(1, single_number(INTS(1)));
}

TEST(negatives) {
    CHECK_INT(-5, single_number(INTS(-1, -5, -1)));
}

int main(void) {
    RUN(examples);
    RUN(negatives);
    return test_failures != 0;
}
