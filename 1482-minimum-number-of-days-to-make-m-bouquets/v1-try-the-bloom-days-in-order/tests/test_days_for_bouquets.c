#include "days_for_bouquets.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(3, min_days(INTS(1, 10, 3, 10, 2), 3, 1));
    CHECK_INT(-1, min_days(INTS(1, 10, 3, 10, 2), 3, 2));
    CHECK_INT(12, min_days(INTS(7, 7, 7, 7, 12, 7, 7), 2, 3));
    CHECK_INT(1000000000, min_days(INTS(1000000000, 1000000000), 1, 1));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
