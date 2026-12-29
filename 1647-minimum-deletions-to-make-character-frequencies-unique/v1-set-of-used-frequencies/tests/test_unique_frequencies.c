#include "unique_frequencies.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(0, min_deletions("aab"));
    CHECK_INT(2, min_deletions("aaabbbcc"));
    CHECK_INT(2, min_deletions("ceabaacb"));
    CHECK_INT(3, min_deletions("abcd"));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
