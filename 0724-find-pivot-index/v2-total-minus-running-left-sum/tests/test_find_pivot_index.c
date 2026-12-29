#include "find_pivot_index.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(3, pivot_index(INTS(1, 7, 3, 6, 5, 6)));
    CHECK_INT(-1, pivot_index(INTS(1, 2, 3)));
    CHECK_INT(0, pivot_index(INTS(2, 1, -1)));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
