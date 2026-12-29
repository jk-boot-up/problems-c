#include "min_operations_reduce_x.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(2, min_operations(INTS(1, 1, 4, 2, 3), 5));
    CHECK_INT(-1, min_operations(INTS(5, 6, 7, 8, 9), 4));
    CHECK_INT(5, min_operations(INTS(3, 2, 20, 1, 1, 3), 10));
    CHECK_INT(-1, min_operations(INTS(1, 1), 3));
    CHECK_INT(1, min_operations(INTS(5), 5));
    CHECK_INT(3, min_operations(INTS(1, 2, 3), 6));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
