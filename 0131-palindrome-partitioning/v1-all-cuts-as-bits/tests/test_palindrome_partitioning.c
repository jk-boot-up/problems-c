#include "palindrome_partitioning.h"
#include "vec.h"
#include "test.h"

TEST(aab) {
    CHECK_STRVEC("[a|a|b,aa|b]", partition("aab"));
}

TEST(single) {
    CHECK_STRVEC("[a]", partition("a"));
}

TEST(longer) {
    CHECK_STRVEC("[a|b|b|a,a|bb|a,abba]", partition("abba"));
}

int main(void) {
    RUN(aab);
    RUN(single);
    RUN(longer);
    return test_failures != 0;
}
