#include "max_vowels.h"
#include "test.h"

TEST(counts) {
    CHECK_INT(3, max_vowels("abciiidef", 3));
    CHECK_INT(2, max_vowels("aeiou", 2));
    CHECK_INT(2, max_vowels("leetcode", 3));
    CHECK_INT(0, max_vowels("rhythms", 4));
}

int main(void) {
    RUN(counts);
    return test_failures != 0;
}
