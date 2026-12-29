#include "couples_holding_hands.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(1, min_swaps_couples(INTS(0, 2, 1, 3)));
    CHECK_INT(0, min_swaps_couples(INTS(3, 2, 0, 1)));
    CHECK_INT(2, min_swaps_couples(INTS(0, 2, 4, 1, 3, 5)));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
