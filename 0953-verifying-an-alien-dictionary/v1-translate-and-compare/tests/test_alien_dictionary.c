#include "alien_dictionary.h"
#include "test.h"

TEST(examples) {
    CHECK(is_alien_sorted(STRS("hello", "leetcode"), "hlabcdefgijkmnopqrstuvwxyz"));
    CHECK(!is_alien_sorted(STRS("word", "world", "row"), "worldabcefghijkmnpqstuvxyz"));
    CHECK(!is_alien_sorted(STRS("apple", "app"), "abcdefghijklmnopqrstuvwxyz"));
    CHECK(is_alien_sorted(STRS("app", "apple"), "abcdefghijklmnopqrstuvwxyz"));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
