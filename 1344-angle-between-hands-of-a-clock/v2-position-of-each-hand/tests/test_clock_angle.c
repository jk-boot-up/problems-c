#include "clock_angle.h"
#include "test.h"

TEST(examples) {
    CHECK_NEAR(165.0, angle_clock(12, 30));
    CHECK_NEAR(75.0, angle_clock(3, 30));
    CHECK_NEAR(7.5, angle_clock(3, 15));
    CHECK_NEAR(0.0, angle_clock(12, 0));
    CHECK_NEAR(76.5, angle_clock(1, 57));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
