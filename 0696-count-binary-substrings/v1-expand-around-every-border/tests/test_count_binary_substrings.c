#include "count_binary_substrings.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(6, count_binary_substrings("00110011"));
    CHECK_INT(4, count_binary_substrings("10101"));
    CHECK_INT(0, count_binary_substrings("000"));
    CHECK_INT(3, count_binary_substrings("00011111"));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
