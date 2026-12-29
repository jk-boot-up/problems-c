#include "array_nesting.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(4, array_nesting(INTS(5, 4, 0, 3, 1, 6, 2)));
    CHECK_INT(1, array_nesting(INTS(0, 1, 2)));
    CHECK_INT(3, array_nesting(INTS(1, 2, 0)));
    CHECK_INT(2, array_nesting(INTS(1, 0, 3, 2)));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
