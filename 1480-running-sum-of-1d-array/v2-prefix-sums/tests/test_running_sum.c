#include "running_sum.h"
#include "test.h"

TEST(examples) {
    int out[5];
    running_sum(INTS(1, 2, 3, 4), out);
    CHECK_ARR(out, 4, 1, 3, 6, 10);
    running_sum(INTS(3, 1, 2, 10, 1), out);
    CHECK_ARR(out, 5, 3, 4, 6, 16, 17);
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
