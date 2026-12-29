#include "subarray_bitwise_ors.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(1, subarray_bitwise_ors(INTS(0)));
    CHECK_INT(3, subarray_bitwise_ors(INTS(1, 1, 2)));
    CHECK_INT(6, subarray_bitwise_ors(INTS(1, 2, 4)));
    CHECK_INT(6, subarray_bitwise_ors(INTS(3, 8, 4)));
}

TEST(all_bits) {
    int powers[31];
    for (int i = 0; i < 31; i++) powers[30 - i] = 1 << i;
    CHECK_INT(31 * 32 / 2, subarray_bitwise_ors(powers, 31));
}

int main(void) {
    RUN(examples);
    RUN(all_bits);
    return test_failures != 0;
}
