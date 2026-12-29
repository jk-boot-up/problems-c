#include "delete_operation_two_strings.h"
#include "test.h"

TEST(deletions) {
    CHECK_INT(2, min_distance("sea", "eat"));
    CHECK_INT(4, min_distance("leetcode", "etco"));
    CHECK_INT(0, min_distance("a", "a"));
    CHECK_INT(6, min_distance("abc", "def"));
    CHECK_INT(2, min_distance("abcde", "ace"));
}

int main(void) {
    RUN(deletions);
    return test_failures != 0;
}
