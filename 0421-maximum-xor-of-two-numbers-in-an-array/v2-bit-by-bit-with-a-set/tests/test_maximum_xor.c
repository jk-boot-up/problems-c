#include "maximum_xor.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(28, find_maximum_xor(INTS(3, 10, 5, 25, 2, 8)));
    CHECK_INT(127, find_maximum_xor(INTS(14, 70, 53, 83, 49, 91, 36, 80, 92, 51, 66, 70)));
    CHECK_INT(0, find_maximum_xor(INTS(7)));
    CHECK_INT(2147483647, find_maximum_xor(INTS(0, 2147483647)));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
