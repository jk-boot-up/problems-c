#include "count_patterns_in_word.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(3, num_of_strings(STRS("a", "abc", "bc", "d"), "abc"));
    CHECK_INT(2, num_of_strings(STRS("a", "b", "c"), "aaaaabbbbb"));
    CHECK_INT(3, num_of_strings(STRS("a", "a", "a"), "ab"));
    CHECK_INT(3, num_of_strings(STRS("he", "she", "hers", "his"), "ushers"));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
