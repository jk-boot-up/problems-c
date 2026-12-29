#include "steps_to_one.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(6, num_steps("1101"));
    CHECK_INT(1, num_steps("10"));
    CHECK_INT(0, num_steps("1"));
    CHECK_INT(9, num_steps("11111111"));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
