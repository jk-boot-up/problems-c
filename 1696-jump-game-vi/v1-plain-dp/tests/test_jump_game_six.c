#include "jump_game_six.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(7, max_result(INTS(1, -1, -2, 4, -7, 3), 2));
    CHECK_INT(17, max_result(INTS(10, -5, -2, 4, 0, 3), 3));
    CHECK_INT(0, max_result(INTS(1, -5, -20, 4, -1, 3, -6, -3), 2));
    CHECK_INT(-5, max_result(INTS(-5), 9));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
