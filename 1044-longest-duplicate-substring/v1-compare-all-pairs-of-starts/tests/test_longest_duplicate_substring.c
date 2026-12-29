#include "longest_duplicate_substring.h"
#include "test.h"

TEST(examples) {
    CHECK_STR_FREE("ana", longest_dup_substring("banana"));
    CHECK_STR_FREE("", longest_dup_substring("abcd"));
    CHECK_STR_FREE("aaaa", longest_dup_substring("aaaaa"));
    CHECK_STR_FREE("abc", longest_dup_substring("abcxabcy"));
}

TEST(only_one_letter) {
    char text[301];
    memset(text, 'a', 300);
    text[300] = '\0';
    CHECK_STR_FREE(text + 1, longest_dup_substring(text));
}

int main(void) {
    RUN(examples);
    RUN(only_one_letter);
    return test_failures != 0;
}
