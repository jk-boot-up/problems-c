#include "minimum_flips.h"
#include "test.h"

TEST(flips) {
    CHECK_INT(3, min_flips(2, 6, 5));
    CHECK_INT(1, min_flips(4, 2, 7));
    CHECK_INT(0, min_flips(1, 2, 3));
}

int main(void) {
    RUN(flips);
    return test_failures != 0;
}
