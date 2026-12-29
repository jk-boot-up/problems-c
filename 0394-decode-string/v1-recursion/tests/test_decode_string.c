#include "decode_string.h"
#include "test.h"

TEST(decodes) {
    CHECK_STR_FREE("aaabcbc", decode_string("3[a]2[bc]"));
    CHECK_STR_FREE("accaccacc", decode_string("3[a2[c]]"));
    CHECK_STR_FREE("abcabccdcdcdef", decode_string("2[abc]3[cd]ef"));
    CHECK_STR_FREE("aaaaaaaaaa", decode_string("10[a]"));
}

int main(void) {
    RUN(decodes);
    return test_failures != 0;
}
