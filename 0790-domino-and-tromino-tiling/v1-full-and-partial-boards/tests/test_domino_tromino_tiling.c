#include "domino_tromino_tiling.h"
#include "test.h"

TEST(counts) {
    CHECK_INT(1, num_tilings(1));
    CHECK_INT(2, num_tilings(2));
    CHECK_INT(5, num_tilings(3));
    CHECK_INT(11, num_tilings(4));
    CHECK_INT(24, num_tilings(5));
    CHECK_INT(312342182, num_tilings(30));
}

int main(void) {
    RUN(counts);
    return test_failures != 0;
}
