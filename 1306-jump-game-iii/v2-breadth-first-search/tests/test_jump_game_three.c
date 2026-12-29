#include "jump_game_three.h"
#include "test.h"

TEST(examples) {
    CHECK(can_reach(INTS(4, 2, 3, 0, 3, 1, 2), 5));
    CHECK(can_reach(INTS(4, 2, 3, 0, 3, 1, 2), 0));
    CHECK(!can_reach(INTS(3, 0, 2, 1, 2), 2));
    CHECK(can_reach(INTS(0), 0));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
