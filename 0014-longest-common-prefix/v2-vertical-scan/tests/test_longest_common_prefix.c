#include "longest_common_prefix.h"
#include "test.h"

TEST(shared_prefix) {
    CHECK_STR_FREE("fl", longest_common_prefix(STRS("flower", "flow", "flight")));
}

TEST(no_prefix) {
    CHECK_STR_FREE("", longest_common_prefix(STRS("dog", "racecar", "car")));
}

TEST(single_string) {
    CHECK_STR_FREE("alone", longest_common_prefix(STRS("alone")));
}

TEST(one_is_prefix_of_other) {
    CHECK_STR_FREE("ab", longest_common_prefix(STRS("abc", "ab")));
}

int main(void) {
    RUN(shared_prefix);
    RUN(no_prefix);
    RUN(single_string);
    RUN(one_is_prefix_of_other);
    return test_failures != 0;
}
