#include "find_minimum_rotated.h"
#include "test.h"

TEST(rotated) {
    CHECK_INT(1, find_min(INTS(3, 4, 5, 1, 2)));
    CHECK_INT(0, find_min(INTS(4, 5, 6, 7, 0, 1, 2)));
}

TEST(not_rotated) {
    CHECK_INT(11, find_min(INTS(11, 13, 15, 17)));
}

TEST(single) {
    CHECK_INT(5, find_min(INTS(5)));
}

int main(void) {
    RUN(rotated);
    RUN(not_rotated);
    RUN(single);
    return test_failures != 0;
}
