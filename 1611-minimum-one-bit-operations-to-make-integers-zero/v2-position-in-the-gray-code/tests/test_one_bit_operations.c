#include "one_bit_operations.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(2, minimum_one_bit_operations(3));
    CHECK_INT(4, minimum_one_bit_operations(6));
    CHECK_INT(0, minimum_one_bit_operations(0));
    CHECK_INT(14, minimum_one_bit_operations(9));
    CHECK_INT(1023, minimum_one_bit_operations(512));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
