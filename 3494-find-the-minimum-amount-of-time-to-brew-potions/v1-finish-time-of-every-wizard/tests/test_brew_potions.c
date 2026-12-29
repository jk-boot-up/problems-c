#include "brew_potions.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(110, min_time(INTS(1, 5, 2, 4), INTS(5, 1, 4, 2)));
    CHECK_INT(5, min_time(INTS(1, 1, 1), INTS(1, 1, 1)));
    CHECK_INT(21, min_time(INTS(1, 2, 3, 4), INTS(1, 2)));
    CHECK_INT(25000000, min_time(INTS(5000), INTS(5000)));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
