#include "longest_substring.h"
#include "test.h"

TEST(finds) {
    CHECK_INT(3, length_of_longest_substring("abcabcbb"));
    CHECK_INT(1, length_of_longest_substring("bbbbb"));
    CHECK_INT(3, length_of_longest_substring("pwwkew"));
    CHECK_INT(2, length_of_longest_substring("abba"));
    CHECK_INT(3, length_of_longest_substring("dvdf"));
}

TEST(empty) {
    CHECK_INT(0, length_of_longest_substring(""));
}

int main(void) {
    RUN(finds);
    RUN(empty);
    return test_failures != 0;
}
