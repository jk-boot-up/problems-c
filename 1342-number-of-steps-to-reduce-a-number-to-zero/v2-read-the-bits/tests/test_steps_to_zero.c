#include "steps_to_zero.h"
#include "test.h"

TEST(steps) {
    CHECK_INT(6, number_of_steps(14));
    CHECK_INT(4, number_of_steps(8));
    CHECK_INT(12, number_of_steps(123));
    CHECK_INT(0, number_of_steps(0));
}

int main(void) {
    RUN(steps);
    return test_failures != 0;
}
