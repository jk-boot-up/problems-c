#include "max_substring_occurrences.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(2, max_freq("aababcaab", 2, 3, 4));
    CHECK_INT(2, max_freq("aaaa", 1, 3, 3));
    CHECK_INT(3, max_freq("aabcabcab", 2, 2, 3));
    CHECK_INT(0, max_freq("abcde", 2, 3, 3));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
