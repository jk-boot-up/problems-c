#include "maximum_absolute_sum.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(5, max_absolute_sum(INTS(1, -3, 2, 3, -4)));
    CHECK_INT(8, max_absolute_sum(INTS(2, -5, 1, -4, 3, -2)));
    CHECK_INT(0, max_absolute_sum(INTS(0)));
    CHECK_INT(3, max_absolute_sum(INTS(-1, -2)));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
