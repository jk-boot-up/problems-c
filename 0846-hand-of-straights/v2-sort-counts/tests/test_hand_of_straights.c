#include "hand_of_straights.h"
#include "test.h"

TEST(examples) {
    CHECK(is_n_straight_hand(INTS(1, 2, 3, 6, 2, 3, 4, 7, 8), 3));
    CHECK(!is_n_straight_hand(INTS(1, 2, 3, 4, 5), 4));
    CHECK(is_n_straight_hand(INTS(8, 10, 12), 1));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
