#include "reverse_bits.h"
#include "test.h"

TEST(example1) {
    CHECK_INT(964176192, reverse_bits(43261596));
}

TEST(high_bit) {
    CHECK_INT(3221225471, reverse_bits(4294967293));
}

TEST(one) {
    CHECK_INT(2147483648, reverse_bits(1));
}

int main(void) {
    RUN(example1);
    RUN(high_bit);
    RUN(one);
    return test_failures != 0;
}
