#include "min_steps_anagram.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(1, min_steps("bab", "aba"));
    CHECK_INT(5, min_steps("leetcode", "practice"));
    CHECK_INT(0, min_steps("anagram", "mangaar"));
    CHECK_INT(2, min_steps("aa", "bb"));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
