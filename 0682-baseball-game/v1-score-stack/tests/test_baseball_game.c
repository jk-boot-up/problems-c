#include "baseball_game.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(30, cal_points(STRS("5", "2", "C", "D", "+")));
    CHECK_INT(27, cal_points(STRS("5", "-2", "4", "C", "D", "9", "+", "+")));
    CHECK_INT(0, cal_points(STRS("1", "C")));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
