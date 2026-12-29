#include "smaller_than_current.h"
#include "test.h"

TEST(examples) {
    int out[5];
    smaller_numbers_than_current(INTS(8, 1, 2, 2, 3), out);
    CHECK_ARR(out, 5, 4, 0, 1, 1, 3);
    smaller_numbers_than_current(INTS(6, 5, 4, 8), out);
    CHECK_ARR(out, 4, 2, 1, 0, 3);
    smaller_numbers_than_current(INTS(7, 7, 7, 7), out);
    CHECK_ARR(out, 4, 0, 0, 0, 0);
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
