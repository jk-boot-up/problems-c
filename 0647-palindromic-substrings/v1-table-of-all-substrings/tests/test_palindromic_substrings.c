#include "palindromic_substrings.h"
#include "test.h"

TEST(counts) {
    CHECK_INT(3, count_substrings("abc"));
    CHECK_INT(6, count_substrings("aaa"));
    CHECK_INT(1, count_substrings("a"));
    CHECK_INT(6, count_substrings("abba"));
}

int main(void) {
    RUN(counts);
    return test_failures != 0;
}
