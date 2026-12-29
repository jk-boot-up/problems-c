#include "minimize_xor.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(3, minimize_xor(3, 5));
    CHECK_INT(3, minimize_xor(1, 12));
    CHECK_INT(24, minimize_xor(25, 72));
    CHECK_INT(1000000000, minimize_xor(1000000000, 1000000000));
    CHECK_INT(8, minimize_xor(13, 1));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
