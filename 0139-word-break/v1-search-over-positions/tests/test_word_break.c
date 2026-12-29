#include "word_break.h"
#include "test.h"

TEST(examples) {
    CHECK(word_break("leetcode", STRS("leet", "code")));
    CHECK(word_break("applepenapple", STRS("apple", "pen")));
    CHECK(!word_break("catsandog", STRS("cats", "dog", "sand", "and", "cat")));
}

TEST(long_repeated) {
    char s[152];
    memset(s, 'a', 150);
    s[150] = 'b';
    s[151] = '\0';
    CHECK(!word_break(s, STRS("a", "aa", "aaa", "aaaa")));
}

int main(void) {
    RUN(examples);
    RUN(long_repeated);
    return test_failures != 0;
}
