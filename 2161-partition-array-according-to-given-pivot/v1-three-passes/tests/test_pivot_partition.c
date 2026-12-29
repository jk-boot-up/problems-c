#include "pivot_partition.h"
#include "test.h"

TEST(examples) {
    int out[7];
    pivot_array(INTS(9, 12, 5, 10, 14, 3, 10), 10, out);
    CHECK_ARR(out, 7, 9, 5, 3, 10, 10, 12, 14);
    pivot_array(INTS(-3, 4, 3, 2), 2, out);
    CHECK_ARR(out, 4, -3, 2, 4, 3);
    pivot_array(INTS(7), 7, out);
    CHECK_ARR(out, 1, 7);
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
