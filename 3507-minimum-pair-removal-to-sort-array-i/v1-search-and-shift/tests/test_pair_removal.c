#include "pair_removal.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(2, minimum_pair_removal(INTS(5, 2, 3, 1)));
    CHECK_INT(0, minimum_pair_removal(INTS(1, 2, 2)));
    CHECK_INT(1, minimum_pair_removal(INTS(2, 1)));
    CHECK_INT(0, minimum_pair_removal(INTS(7)));
    CHECK_INT(4, minimum_pair_removal(INTS(3, -2, 4, -5, 1)));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
