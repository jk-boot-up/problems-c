#include "set_mismatch.h"
#include "test.h"

TEST(examples) {
    int out[2];
    find_error_nums(INTS(1, 2, 2, 4), out);
    CHECK_ARR(out, 2, 2, 3);
    find_error_nums(INTS(1, 1), out);
    CHECK_ARR(out, 2, 1, 2);
    find_error_nums(INTS(3, 2, 3), out);
    CHECK_ARR(out, 2, 3, 1);
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
