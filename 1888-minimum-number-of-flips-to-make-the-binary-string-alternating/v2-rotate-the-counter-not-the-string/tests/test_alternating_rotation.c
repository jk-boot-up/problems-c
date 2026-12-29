#include "alternating_rotation.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(2, min_flips("111000"));
    CHECK_INT(0, min_flips("010"));
    CHECK_INT(1, min_flips("1110"));
    CHECK_INT(0, min_flips("01001"));
    CHECK_INT(0, min_flips("1"));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
