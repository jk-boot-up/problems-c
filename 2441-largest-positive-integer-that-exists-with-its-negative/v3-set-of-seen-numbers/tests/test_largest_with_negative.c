#include "largest_with_negative.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(3, find_max_k(INTS(-1, 2, -3, 3)));
    CHECK_INT(7, find_max_k(INTS(-1, 10, 6, 7, -7, 1)));
    CHECK_INT(-1, find_max_k(INTS(-10, 8, 6, 7, -2, -3)));
    CHECK_INT(1, find_max_k(INTS(1, 1, -1)));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
