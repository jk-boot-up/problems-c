#include "make_array_continuous.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(0, min_operations(INTS(4, 2, 5, 3)));
    CHECK_INT(1, min_operations(INTS(1, 2, 3, 5, 6)));
    CHECK_INT(3, min_operations(INTS(1, 10, 100, 1000)));
    CHECK_INT(2, min_operations(INTS(7, 7, 7)));
    CHECK_INT(0, min_operations(INTS(5)));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
