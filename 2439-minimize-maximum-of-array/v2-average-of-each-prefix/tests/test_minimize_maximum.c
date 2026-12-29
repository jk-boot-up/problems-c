#include "minimize_maximum.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(5, minimize_array_value(INTS(3, 7, 1, 6)));
    CHECK_INT(10, minimize_array_value(INTS(10, 1)));
    CHECK_INT(1000000000, minimize_array_value(INTS(1000000000, 1000000000, 1000000000)));
    CHECK_INT(3, minimize_array_value(INTS(0, 0, 8)));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
