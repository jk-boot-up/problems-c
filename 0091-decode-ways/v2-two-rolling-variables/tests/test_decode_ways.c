#include "decode_ways.h"
#include "test.h"

TEST(counts) {
    CHECK_INT(2, num_decodings("12"));
    CHECK_INT(3, num_decodings("226"));
    CHECK_INT(0, num_decodings("06"));
    CHECK_INT(1, num_decodings("10"));
    CHECK_INT(1, num_decodings("2101"));
    CHECK_INT(2, num_decodings("11106"));
}

int main(void) {
    RUN(counts);
    return test_failures != 0;
}
