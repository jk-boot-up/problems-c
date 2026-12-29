#include "robot_bounded_in_circle.h"
#include "test.h"

TEST(examples) {
    CHECK(is_robot_bounded("GGLLGG"));
    CHECK(!is_robot_bounded("GG"));
    CHECK(is_robot_bounded("GL"));
    CHECK(!is_robot_bounded("GLRG"));
    CHECK(!is_robot_bounded("GLGLGGLGL"));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
