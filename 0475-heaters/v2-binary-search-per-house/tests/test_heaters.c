#include "heaters.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(1, find_radius(INTS(1, 2, 3), INTS(2)));
    CHECK_INT(1, find_radius(INTS(1, 2, 3, 4), INTS(1, 4)));
    CHECK_INT(3, find_radius(INTS(1, 5), INTS(2)));
    CHECK_INT(0, find_radius(INTS(1, 2, 3), INTS(3, 2, 1)));
    CHECK_INT(9, find_radius(INTS(1, 10), INTS(10)));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
