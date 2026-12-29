#include "number_of1_bits.h"
#include "test.h"

TEST(counts) {
    CHECK_INT(3, hamming_weight(11));
    CHECK_INT(1, hamming_weight(128));
    CHECK_INT(30, hamming_weight(2147483645));
    CHECK_INT(1, hamming_weight(1));
}

int main(void) {
    RUN(counts);
    return test_failures != 0;
}
