#include "operations_to_zero.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(3, count_operations(2, 3));
    CHECK_INT(1, count_operations(10, 10));
    CHECK_INT(0, count_operations(0, 5));
    CHECK_INT(100000, count_operations(100000, 1));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
