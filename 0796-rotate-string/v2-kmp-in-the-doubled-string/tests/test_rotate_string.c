#include "rotate_string.h"
#include "test.h"

TEST(examples) {
    CHECK(rotate_string("abcde", "cdeab"));
    CHECK(!rotate_string("abcde", "abced"));
    CHECK(!rotate_string("aa", "a"));
    CHECK(rotate_string("aab", "aba"));
    CHECK(rotate_string("x", "x"));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
