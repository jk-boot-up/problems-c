#include "smallest_or_subarrays.h"
#include "test.h"

TEST(examples) {
    int out[5];
    smallest_subarrays(INTS(1, 0, 2, 1, 3), out);
    CHECK_ARR(out, 5, 3, 3, 2, 2, 1);
    smallest_subarrays(INTS(1, 2), out);
    CHECK_ARR(out, 2, 2, 1);
    smallest_subarrays(INTS(0, 0), out);
    CHECK_ARR(out, 2, 1, 1);
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
