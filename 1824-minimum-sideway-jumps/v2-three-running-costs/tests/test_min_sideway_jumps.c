#include "min_sideway_jumps.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(2, min_side_jumps(INTS(0, 1, 2, 3, 0)));
    CHECK_INT(0, min_side_jumps(INTS(0, 1, 1, 3, 3, 0)));
    CHECK_INT(2, min_side_jumps(INTS(0, 2, 1, 0, 3, 0)));
    CHECK_INT(0, min_side_jumps(INTS(0, 0)));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
