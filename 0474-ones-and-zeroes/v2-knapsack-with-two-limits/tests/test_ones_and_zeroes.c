#include "ones_and_zeroes.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(4, find_max_form(STRS("10", "0001", "111001", "1", "0"), 5, 3));
    CHECK_INT(2, find_max_form(STRS("10", "0", "1"), 1, 1));
    CHECK_INT(0, find_max_form(STRS("000"), 1, 1));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
