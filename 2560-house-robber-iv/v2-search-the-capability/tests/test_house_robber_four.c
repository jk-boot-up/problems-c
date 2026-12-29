#include "house_robber_four.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(5, min_capability(INTS(2, 3, 5, 9), 2));
    CHECK_INT(2, min_capability(INTS(2, 7, 9, 3, 1), 2));
    CHECK_INT(9, min_capability(INTS(9, 9, 9), 1));
    CHECK_INT(4, min_capability(INTS(4, 1, 3, 1, 2), 3));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
