#include "tallest_billboard.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(6, tallest_billboard(INTS(1, 2, 3, 6)));
    CHECK_INT(10, tallest_billboard(INTS(1, 2, 3, 4, 5, 6)));
    CHECK_INT(0, tallest_billboard(INTS(1, 2)));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
