#include "closest_to_zero.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(1, find_closest_number(INTS(-4, -2, 1, 4, 8)));
    CHECK_INT(1, find_closest_number(INTS(2, -1, 1)));
    CHECK_INT(-3, find_closest_number(INTS(-3, 5, -7)));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
