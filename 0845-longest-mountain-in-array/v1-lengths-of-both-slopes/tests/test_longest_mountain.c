#include "longest_mountain.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(5, longest_mountain(INTS(2, 1, 4, 7, 3, 2, 5)));
    CHECK_INT(0, longest_mountain(INTS(2, 2, 2)));
    CHECK_INT(0, longest_mountain(INTS(1, 2, 3)));
    CHECK_INT(3, longest_mountain(INTS(0, 1, 0, 1, 0)));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
