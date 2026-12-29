#include "jump_game.h"
#include "test.h"

TEST(reachable) {
    CHECK(can_jump(INTS(2, 3, 1, 1, 4)));
}

TEST(blocked_by_zero) {
    CHECK(!can_jump(INTS(3, 2, 1, 0, 4)));
}

TEST(single_element) {
    CHECK(can_jump(INTS(0)));
}

int main(void) {
    RUN(reachable);
    RUN(blocked_by_zero);
    RUN(single_element);
    return test_failures != 0;
}
