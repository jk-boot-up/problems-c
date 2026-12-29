#include "nice_pairs.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(2, count_nice_pairs(INTS(42, 11, 1, 97)));
    CHECK_INT(4, count_nice_pairs(INTS(13, 10, 35, 24, 76)));
    CHECK_INT(0, count_nice_pairs(INTS(12)));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
