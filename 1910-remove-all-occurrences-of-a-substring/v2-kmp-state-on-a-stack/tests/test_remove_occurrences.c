#include "remove_occurrences.h"
#include "test.h"

TEST(examples) {
    CHECK_STR_FREE("dab", remove_occurrences("daabcbaabcbc", "abc"));
    CHECK_STR_FREE("ab", remove_occurrences("axxxxyyyyb", "xy"));
    CHECK_STR_FREE("", remove_occurrences("aaaa", "a"));
    CHECK_STR_FREE("ab", remove_occurrences("ab", "abc"));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
