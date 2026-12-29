#include "max_product_word_lengths.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(16, max_product(STRS("abcw", "baz", "foo", "bar", "xtfn", "abcdef")));
    CHECK_INT(4, max_product(STRS("a", "ab", "abc", "d", "cd", "bcd", "abcd")));
    CHECK_INT(0, max_product(STRS("a", "aa", "aaa", "aaaa")));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
