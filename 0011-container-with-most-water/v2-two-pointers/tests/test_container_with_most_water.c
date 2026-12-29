#include "container_with_most_water.h"
#include "test.h"

TEST(example1) {
    CHECK_INT(49, max_area(INTS(1, 8, 6, 2, 5, 4, 8, 3, 7)));
}

TEST(two_lines) {
    CHECK_INT(1, max_area(INTS(1, 1)));
}

TEST(decreasing) {
    CHECK_INT(16, max_area(INTS(4, 3, 2, 1, 4)));
}

int main(void) {
    RUN(example1);
    RUN(two_lines);
    RUN(decreasing);
    return test_failures != 0;
}
