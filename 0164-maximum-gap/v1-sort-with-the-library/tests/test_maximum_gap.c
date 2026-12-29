#include "maximum_gap.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(3, maximum_gap(INTS(3, 6, 9, 1)));
    CHECK_INT(0, maximum_gap(INTS(10)));
    CHECK_INT(0, maximum_gap(INTS(5, 5, 5)));
    CHECK_INT(999999999, maximum_gap(INTS(1, 1000000000)));
    CHECK_INT(9, maximum_gap(INTS(15, 1, 24, 3, 6, 2)));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
