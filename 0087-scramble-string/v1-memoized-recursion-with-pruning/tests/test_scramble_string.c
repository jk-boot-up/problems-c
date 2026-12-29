#include "scramble_string.h"
#include "test.h"

TEST(checks) {
    CHECK(is_scramble("great", "rgeat"));
    CHECK(!is_scramble("abcde", "caebd"));
    CHECK(is_scramble("a", "a"));
    CHECK(is_scramble("abcdbdacbdac", "bdacabcdbdac"));
}

int main(void) {
    RUN(checks);
    return test_failures != 0;
}
