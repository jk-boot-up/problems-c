#include "frog_jump.h"
#include "test.h"

TEST(examples) {
    CHECK(can_cross(INTS(0, 1, 3, 5, 6, 8, 12, 17)));
    CHECK(!can_cross(INTS(0, 1, 2, 3, 4, 8, 9, 11)));
    CHECK(!can_cross(INTS(0, 2)));
    CHECK(can_cross(INTS(0, 1)));
    CHECK(!can_cross(INTS(0, 1, 3, 6, 10, 13, 15, 18, 2000000000)));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
