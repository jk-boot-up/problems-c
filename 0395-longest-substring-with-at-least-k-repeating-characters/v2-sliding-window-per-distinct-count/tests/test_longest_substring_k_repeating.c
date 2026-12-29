#include "longest_substring_k_repeating.h"
#include "test.h"

TEST(longest) {
    CHECK_INT(3, longest_substring("aaabb", 3));
    CHECK_INT(5, longest_substring("ababbc", 2));
    CHECK_INT(0, longest_substring("a", 2));
    CHECK_INT(1, longest_substring("a", 1));
    CHECK_INT(3, longest_substring("bbaaacbd", 3));
    CHECK_INT(0, longest_substring("ababacb", 3));
    CHECK_INT(6, longest_substring("aaabbbcdd", 3));
}

int main(void) {
    RUN(longest);
    return test_failures != 0;
}
