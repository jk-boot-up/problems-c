#include "flip_three_to_ones.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(3, min_operations(INTS(0, 1, 1, 1, 0, 0)));
    CHECK_INT(-1, min_operations(INTS(0, 1, 1, 1)));
    CHECK_INT(0, min_operations(INTS(1, 1, 1)));
    CHECK_INT(1, min_operations(INTS(0, 0, 0)));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
