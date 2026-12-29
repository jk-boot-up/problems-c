#include "ice_cream_bars.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(4, max_ice_cream(INTS(1, 3, 2, 4, 1), 7));
    CHECK_INT(0, max_ice_cream(INTS(10, 6, 8, 7, 7, 8), 5));
    CHECK_INT(6, max_ice_cream(INTS(1, 6, 3, 1, 2, 5), 20));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
