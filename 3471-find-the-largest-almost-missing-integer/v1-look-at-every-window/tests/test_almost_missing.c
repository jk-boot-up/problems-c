#include "almost_missing.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(7, largest_integer(INTS(3, 9, 2, 1, 7), 3));
    CHECK_INT(3, largest_integer(INTS(3, 9, 7, 2, 1, 7), 4));
    CHECK_INT(-1, largest_integer(INTS(0, 0), 1));
    CHECK_INT(4, largest_integer(INTS(4, 4), 2));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
