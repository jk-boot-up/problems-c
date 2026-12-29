#include "rearranging_fruits.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(1, min_cost((int[]){4, 2, 2, 2}, (int[]){1, 4, 1, 2}, 4));
    CHECK_INT(-1, min_cost((int[]){2, 3, 4, 1}, (int[]){3, 2, 5, 1}, 4));
    CHECK_INT(0, min_cost((int[]){5}, (int[]){5}, 1));
    CHECK_INT(4, min_cost((int[]){1, 1, 8, 8, 9, 9}, (int[]){1, 1, 7, 7, 6, 6}, 6));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
