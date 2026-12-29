#include "move_chips.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(1, min_cost_to_move_chips(INTS(1, 2, 3)));
    CHECK_INT(2, min_cost_to_move_chips(INTS(2, 2, 2, 3, 3)));
    CHECK_INT(1, min_cost_to_move_chips(INTS(1, 1000000000)));
    CHECK_INT(0, min_cost_to_move_chips(INTS(4, 8)));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
