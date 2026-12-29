#include "min_cost_to_equalize.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(8, min_cost((int[]){1, 3, 5, 2}, (int[]){2, 3, 1, 14}, 4));
    CHECK_INT(0, min_cost((int[]){2, 2, 2, 2, 2}, (int[]){4, 2, 8, 1, 3}, 5));
    CHECK_INT(999999000000, min_cost((int[]){1, 1000000}, (int[]){1000000, 1000000}, 2));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
