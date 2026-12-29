#include "three_odds.h"
#include "test.h"

TEST(examples) {
    CHECK(!three_consecutive_odds(INTS(2, 6, 4, 1)));
    CHECK(three_consecutive_odds(INTS(1, 2, 34, 3, 4, 5, 7, 23, 12)));
    CHECK(!three_consecutive_odds(INTS(1, 1)));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
