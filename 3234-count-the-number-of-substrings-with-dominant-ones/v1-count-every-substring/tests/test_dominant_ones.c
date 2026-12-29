#include "dominant_ones.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(5, number_of_substrings("00011"));
    CHECK_INT(16, number_of_substrings("101101"));
    CHECK_INT(0, number_of_substrings("0"));
    CHECK_INT(10, number_of_substrings("1111"));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
