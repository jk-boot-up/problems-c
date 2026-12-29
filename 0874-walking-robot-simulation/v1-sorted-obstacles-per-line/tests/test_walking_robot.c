#include "walking_robot.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(25, robot_sim(INTS(4, -1, 3), NULL, 0));
    CHECK_INT(65, robot_sim(INTS(4, -1, 4, -2, 4), ROWS(2, {2, 4})));
    CHECK_INT(36, robot_sim(INTS(6, -1, -1, 6), ROWS(2, {0, 0})));
}

TEST(obstacles_on_all_sides) {
    int obstacles[][2] = {{0, 3}, {3, 0}, {0, -4}, {-5, 0}, {1, 1}, {-1, 1}};
    CHECK_INT(4, robot_sim(INTS(9), obstacles, 6));
    CHECK_INT(4, robot_sim(INTS(-1, 9), obstacles, 6));
    CHECK_INT(9, robot_sim(INTS(-1, -1, 9), obstacles, 6));
    CHECK_INT(16, robot_sim(INTS(-2, 9), obstacles, 6));
}

int main(void) {
    RUN(examples);
    RUN(obstacles_on_all_sides);
    return test_failures != 0;
}
