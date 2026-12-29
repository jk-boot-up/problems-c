#include "move_all_balls.h"
#include "test.h"

TEST(examples) {
    int out[6];
    min_operations("110", out);
    CHECK_ARR(out, 3, 1, 1, 3);
    min_operations("001011", out);
    CHECK_ARR(out, 6, 11, 8, 5, 4, 3, 4);
    min_operations("1", out);
    CHECK_ARR(out, 1, 0);
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
