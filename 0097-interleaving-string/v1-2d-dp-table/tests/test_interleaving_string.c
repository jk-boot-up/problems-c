#include "interleaving_string.h"
#include "test.h"

TEST(examples) {
    CHECK(is_interleave("aabcc", "dbbca", "aadbbcbcac"));
    CHECK(!is_interleave("aabcc", "dbbca", "aadbbbaccc"));
    CHECK(is_interleave("", "", ""));
}

TEST(length_mismatch) {
    CHECK(!is_interleave("a", "b", "a"));
}

int main(void) {
    RUN(examples);
    RUN(length_mismatch);
    return test_failures != 0;
}
