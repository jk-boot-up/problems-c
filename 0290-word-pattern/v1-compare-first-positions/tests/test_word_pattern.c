#include "word_pattern.h"
#include "test.h"

TEST(checks) {
    CHECK(word_pattern("abba", "dog cat cat dog"));
    CHECK(!word_pattern("abba", "dog cat cat fish"));
    CHECK(!word_pattern("aaaa", "dog cat cat dog"));
    CHECK(!word_pattern("abba", "dog dog dog dog"));
    CHECK(!word_pattern("ab", "dog"));
}

int main(void) {
    RUN(checks);
    return test_failures != 0;
}
