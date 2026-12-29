#include "climbing_stairs.h"
#include "test.h"

TEST(counts) {
    CHECK_INT(1, climb_stairs(1));
    CHECK_INT(2, climb_stairs(2));
    CHECK_INT(3, climb_stairs(3));
    CHECK_INT(8, climb_stairs(5));
    CHECK_INT(1836311903, climb_stairs(45));
}

int main(void) {
    RUN(counts);
    return test_failures != 0;
}
