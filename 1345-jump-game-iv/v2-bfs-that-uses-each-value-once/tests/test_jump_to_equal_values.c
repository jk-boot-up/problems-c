#include "jump_to_equal_values.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(3, min_jumps(INTS(100, -23, -23, 404, 100, 23, 23, 23, 3, 404)));
    CHECK_INT(0, min_jumps(INTS(7)));
    CHECK_INT(1, min_jumps(INTS(7, 6, 9, 6, 9, 6, 9, 7)));
    CHECK_INT(2, min_jumps(INTS(6, 1, 9)));
    CHECK_INT(3, min_jumps(INTS(11, 22, 7, 7, 7, 7, 7, 7, 7, 22, 13)));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
