#include "maximum_repeating.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(2, max_repeating("ababc", "ab"));
    CHECK_INT(1, max_repeating("ababc", "ba"));
    CHECK_INT(0, max_repeating("ababc", "ac"));
    CHECK_INT(5, max_repeating("aaabaaaabaaabaaaabaaaabaaaabaaaaba", "aaaba"));
    CHECK_INT(3, max_repeating("baaab", "a"));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
