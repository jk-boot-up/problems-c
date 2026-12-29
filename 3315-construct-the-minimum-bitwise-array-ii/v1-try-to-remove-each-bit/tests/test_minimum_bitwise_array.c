#include "minimum_bitwise_array.h"
#include "test.h"

TEST(examples) {
    int out[4];
    min_bitwise_array(INTS(2, 3, 5, 7), out);
    CHECK_ARR(out, 4, -1, 1, 4, 3);
    min_bitwise_array(INTS(11, 13, 31), out);
    CHECK_ARR(out, 3, 9, 12, 15);
    min_bitwise_array(INTS(999999937), out);
    CHECK_ARR(out, 1, 999999936);
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
