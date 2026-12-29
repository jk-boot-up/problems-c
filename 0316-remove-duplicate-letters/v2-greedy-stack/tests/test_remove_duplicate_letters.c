#include "remove_duplicate_letters.h"
#include "test.h"

TEST(examples) {
    CHECK_STR_FREE("abc", remove_duplicate_letters("bcabc"));
    CHECK_STR_FREE("acdb", remove_duplicate_letters("cbacdcbc"));
    CHECK_STR_FREE("a", remove_duplicate_letters("aaa"));
    CHECK_STR_FREE("bac", remove_duplicate_letters("bbcaac"));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
