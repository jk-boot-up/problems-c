#include "jump_game_ii.h"
#include "test.h"

TEST(example1) {
    CHECK_INT(2, jump(INTS(2, 3, 1, 1, 4)));
}

TEST(example2) {
    CHECK_INT(2, jump(INTS(2, 3, 0, 1, 4)));
}

TEST(already_there) {
    CHECK_INT(0, jump(INTS(0)));
}

TEST(one_step_each_time) {
    CHECK_INT(3, jump(INTS(1, 1, 1, 1)));
}

int main(void) {
    RUN(example1);
    RUN(example2);
    RUN(already_there);
    RUN(one_step_each_time);
    return test_failures != 0;
}
