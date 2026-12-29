#include "missing_number.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(2, missing_number(INTS(3, 0, 1)));
    CHECK_INT(2, missing_number(INTS(0, 1)));
    CHECK_INT(8, missing_number(INTS(9, 6, 4, 2, 3, 5, 7, 0, 1)));
}

TEST(zero_missing) {
    CHECK_INT(0, missing_number(INTS(1)));
}

int main(void) {
    RUN(examples);
    RUN(zero_missing);
    return test_failures != 0;
}
