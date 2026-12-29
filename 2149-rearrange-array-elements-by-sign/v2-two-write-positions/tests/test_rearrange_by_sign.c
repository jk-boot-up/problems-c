#include "rearrange_by_sign.h"
#include "test.h"

TEST(examples) {
    int out[6];
    rearrange_array(INTS(3, 1, -2, -5, 2, -4), out);
    CHECK_ARR(out, 6, 3, -2, 1, -5, 2, -4);
    rearrange_array(INTS(-1, 1), out);
    CHECK_ARR(out, 2, 1, -1);
    rearrange_array(INTS(-1, -2, 5, 6), out);
    CHECK_ARR(out, 4, 5, -1, 6, -2);
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
