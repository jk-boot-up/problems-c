#include "generate_parentheses.h"
#include "vec.h"
#include "test.h"

TEST(three) {
    CHECK_STRVEC("[((())),(()()),(())(),()(()),()()()]", generate_parenthesis(3));
}

TEST(one) {
    CHECK_STRVEC("[()]", generate_parenthesis(1));
}

TEST(catalan_count) {
    StrVec out = generate_parenthesis(8);
    CHECK_INT(1430, out.len);
    strvec_free(&out);
}

int main(void) {
    RUN(three);
    RUN(one);
    RUN(catalan_count);
    return test_failures != 0;
}
