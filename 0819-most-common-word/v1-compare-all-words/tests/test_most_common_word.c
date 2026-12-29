#include "most_common_word.h"
#include "test.h"

TEST(examples) {
    CHECK_STR_FREE("ball", most_common_word("Bob hit a ball, the hit BALL flew far after it was hit.", STRS("hit")));
    CHECK_STR_FREE("a", most_common_word("a.", NULL, 0));
    CHECK_STR_FREE("b", most_common_word("a, a, a, a, b,b,b,c, c", STRS("a")));
    CHECK_STR_FREE("end", most_common_word("the End", STRS("the")));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
