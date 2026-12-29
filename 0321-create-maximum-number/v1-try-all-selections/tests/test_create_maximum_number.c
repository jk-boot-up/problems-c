#include "create_maximum_number.h"
#include "test.h"

TEST(examples) {
    int out[5];
    max_number(INTS(3, 4, 6, 5), INTS(9, 1, 2, 5, 8, 3), 5, out);
    CHECK_ARR(out, 5, 9, 8, 6, 5, 3);
    max_number(INTS(6, 7), INTS(6, 0, 4), 5, out);
    CHECK_ARR(out, 5, 6, 7, 6, 0, 4);
    max_number(INTS(3, 9), INTS(8, 9), 3, out);
    CHECK_ARR(out, 3, 9, 8, 9);
    max_number(INTS(0), INTS(0), 1, out);
    CHECK_ARR(out, 1, 0);
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
