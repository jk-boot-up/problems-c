#include "minimum_replacements.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(2, minimum_replacement(INTS(3, 9, 3)));
    CHECK_INT(0, minimum_replacement(INTS(1, 2, 3, 4, 5)));
    CHECK_INT(6, minimum_replacement(INTS(12, 9, 7, 6, 17, 19, 21)));
    CHECK_INT(99999, minimum_replacement(INTS(100000, 1)));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
