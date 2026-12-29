#include "make_array_increasing.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(3, min_operations(INTS(1, 1, 1)));
    CHECK_INT(14, min_operations(INTS(1, 5, 2, 4, 1)));
    CHECK_INT(0, min_operations(INTS(8)));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
