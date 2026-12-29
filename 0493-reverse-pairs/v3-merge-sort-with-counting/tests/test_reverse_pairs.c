#include "reverse_pairs.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(2, reverse_pairs(INTS(1, 3, 2, 3, 1)));
    CHECK_INT(3, reverse_pairs(INTS(2, 4, 3, 5, 1)));
    CHECK_INT(0, reverse_pairs(INTS(2147483647, 2147483647, 2147483647)));
    CHECK_INT(1, reverse_pairs(INTS(-5, -5)));
    CHECK_INT(0, reverse_pairs(INTS(7)));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
