#include "remove_adjacent_duplicates_ii.h"
#include "test.h"

TEST(removes) {
    CHECK_STR_FREE("abcd", remove_duplicates("abcd", 2));
    CHECK_STR_FREE("aa", remove_duplicates("deeedbbcccbdaa", 3));
    CHECK_STR_FREE("ps", remove_duplicates("pbbcggttciiippooaais", 2));
    CHECK_STR_FREE("", remove_duplicates("aaaa", 2));
    CHECK_STR_FREE("aa", remove_duplicates("aaaaa", 3));
}

int main(void) {
    RUN(removes);
    return test_failures != 0;
}
