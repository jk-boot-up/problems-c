#include "reverse_words.h"
#include "test.h"

TEST(simple) {
    CHECK_STR_FREE("blue is sky the", reverse_words("the sky is blue"));
}

TEST(trims_outer_spaces) {
    CHECK_STR_FREE("world hello", reverse_words("  hello world  "));
}

TEST(collapses_inner_spaces) {
    CHECK_STR_FREE("example good a", reverse_words("a good   example"));
}

int main(void) {
    RUN(simple);
    RUN(trims_outer_spaces);
    RUN(collapses_inner_spaces);
    return test_failures != 0;
}
