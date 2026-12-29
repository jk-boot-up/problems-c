#include "max_difference_digits.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(888, max_diff(555));
    CHECK_INT(8, max_diff(9));
    CHECK_INT(820000, max_diff(123456));
    CHECK_INT(80000, max_diff(10000));
    CHECK_INT(8700, max_diff(9288));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
