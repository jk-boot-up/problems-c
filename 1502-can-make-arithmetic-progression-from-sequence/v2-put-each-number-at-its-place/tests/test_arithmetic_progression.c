#include "arithmetic_progression.h"
#include "test.h"

TEST(examples) {
    CHECK(can_make_arithmetic_progression(INTS(3, 5, 1)));
    CHECK(!can_make_arithmetic_progression(INTS(1, 2, 4)));
    CHECK(can_make_arithmetic_progression(INTS(7, 7, 7)));
    CHECK(!can_make_arithmetic_progression(INTS(1, 3, 3, 7)));
    CHECK(can_make_arithmetic_progression(INTS(20, -10, 0, 10, -20)));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
