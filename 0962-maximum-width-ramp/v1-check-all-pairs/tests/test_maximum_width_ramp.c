#include "maximum_width_ramp.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(4, max_width_ramp(INTS(6, 0, 8, 2, 1, 5)));
    CHECK_INT(7, max_width_ramp(INTS(9, 8, 1, 0, 1, 9, 4, 0, 4, 1)));
    CHECK_INT(0, max_width_ramp(INTS(3, 2, 1)));
    CHECK_INT(1, max_width_ramp(INTS(2, 2)));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
