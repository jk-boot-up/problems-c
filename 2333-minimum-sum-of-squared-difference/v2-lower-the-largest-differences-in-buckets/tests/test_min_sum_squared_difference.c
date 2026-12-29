#include "min_sum_squared_difference.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(579, min_sum_square_diff((int[]){1, 2, 3, 4}, (int[]){2, 10, 20, 19}, 4, 0, 0));
    CHECK_INT(43, min_sum_square_diff((int[]){1, 4, 10, 12}, (int[]){5, 8, 6, 9}, 4, 1, 1));
    CHECK_INT(0, min_sum_square_diff((int[]){1, 2}, (int[]){5, 5}, 2, 1000000000, 1000000000));
    CHECK_INT(9999800001, min_sum_square_diff((int[]){100000}, (int[]){0}, 1, 1, 0));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
