#include "zuma_game.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(-1, find_min_step("WRRBBW", "RB"));
    CHECK_INT(2, find_min_step("WWRRBBWW", "WRBRW"));
    CHECK_INT(2, find_min_step("G", "GGGGG"));
    CHECK_INT(2, find_min_step("RRWWRRBBRR", "WB"));
    CHECK_INT(-1, find_min_step("WWBBWBBWW", "BB"));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
