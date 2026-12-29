#include "count_odds_in_range.h"
#include "test.h"

TEST(count) {
    CHECK_INT(3, count_odds(3, 7));
    CHECK_INT(1, count_odds(8, 10));
    CHECK_INT(0, count_odds(0, 0));
    CHECK_INT(1, count_odds(1, 1));
    CHECK_INT(0, count_odds(2, 2));
    CHECK_INT(5000000, count_odds(0, 10000000));
    CHECK_INT(1, count_odds(999999999, 1000000000));
}

int main(void) {
    RUN(count);
    return test_failures != 0;
}
