#include "ship_within_days.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(15, ship_within_days(INTS(1, 2, 3, 4, 5, 6, 7, 8, 9, 10), 5));
    CHECK_INT(6, ship_within_days(INTS(3, 2, 2, 4, 1, 4), 3));
    CHECK_INT(3, ship_within_days(INTS(1, 2, 3, 1, 1), 4));
    CHECK_INT(9, ship_within_days(INTS(9), 1));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
