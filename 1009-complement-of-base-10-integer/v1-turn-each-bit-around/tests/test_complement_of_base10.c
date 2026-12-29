#include "complement_of_base10.h"
#include "test.h"

TEST(complements) {
    CHECK_INT(2, bitwise_complement(5));
    CHECK_INT(0, bitwise_complement(7));
    CHECK_INT(5, bitwise_complement(10));
    CHECK_INT(1, bitwise_complement(0));
    CHECK_INT(0, bitwise_complement(1));
}

int main(void) {
    RUN(complements);
    return test_failures != 0;
}
