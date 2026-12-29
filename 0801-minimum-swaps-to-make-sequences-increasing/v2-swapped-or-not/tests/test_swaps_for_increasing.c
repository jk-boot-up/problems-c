#include "swaps_for_increasing.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(1, min_swap((int[]){1, 3, 5, 4}, INTS(1, 2, 3, 7)));
    CHECK_INT(1, min_swap((int[]){0, 3, 5, 8, 9}, INTS(2, 1, 4, 6, 9)));
    CHECK_INT(0, min_swap((int[]){1, 2}, INTS(1, 2)));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
