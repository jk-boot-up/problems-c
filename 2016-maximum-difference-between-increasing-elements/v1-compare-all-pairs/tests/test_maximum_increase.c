#include "maximum_increase.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(4, maximum_difference(INTS(7, 1, 5, 4)));
    CHECK_INT(-1, maximum_difference(INTS(9, 4, 3, 2)));
    CHECK_INT(9, maximum_difference(INTS(1, 5, 2, 10)));
    CHECK_INT(-1, maximum_difference(INTS(3, 3)));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
