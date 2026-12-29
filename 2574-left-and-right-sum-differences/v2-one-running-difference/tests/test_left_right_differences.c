#include "left_right_differences.h"
#include "test.h"

TEST(examples) {
    int out[4];
    left_right_difference(INTS(10, 4, 8, 3), out);
    CHECK_ARR(out, 4, 15, 1, 11, 22);
    left_right_difference(INTS(1), out);
    CHECK_ARR(out, 1, 0);
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
