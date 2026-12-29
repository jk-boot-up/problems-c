#include "reduce_integer_to_zero.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(3, min_operations(39));
    CHECK_INT(3, min_operations(54));
    CHECK_INT(1, min_operations(64));
    CHECK_INT(2, min_operations(7));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
