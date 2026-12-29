#include "maximum_sum_one_deletion.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(4, maximum_sum(INTS(1, -2, 0, 3)));
    CHECK_INT(3, maximum_sum(INTS(1, -2, -2, 3)));
    CHECK_INT(-1, maximum_sum(INTS(-1, -1, -1, -1)));
    CHECK_INT(-5, maximum_sum(INTS(-5)));
    CHECK_INT(12, maximum_sum(INTS(4, -9, 8, -1)));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
