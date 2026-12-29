#include "longest_cycle.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(3, longest_cycle(INTS(3, 3, 4, 2, 3)));
    CHECK_INT(-1, longest_cycle(INTS(2, -1, 3, 1)));
    CHECK_INT(4, longest_cycle(INTS(1, 0, 3, 4, 5, 2)));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
